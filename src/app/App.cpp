#include "app/App.h"

#include "core/Log.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>

#include <string>

bool App::init(const AppOptions& options)
{
    m_options = options;

    if (!initWindow())
        return false;

    // ImGui context + SDL3 platform backend. The rendering half of ImGui
    // belongs to the renderer (see Renderer::supportsImGui).
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.IniFilename = nullptr; // don't litter the working directory
    ImGui::StyleColorsDark();
    // Content scale (user's UI zoom), not pixel density: ImGui works in window
    // points and the framebuffer scale already covers Retina. Same as the
    // official imgui example_sdl3_metal4.
    const f32 scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    ImGui::GetStyle().ScaleAllSizes(scale);
    ImGui::GetStyle().FontScaleDpi = scale;
#if defined(RENDERER_BACKEND_METAL)
    ImGui_ImplSDL3_InitForMetal(m_window);
#else
    ImGui_ImplSDL3_InitForVulkan(m_window);
#endif

    int pw = 0, ph = 0;
    SDL_GetWindowSizeInPixels(m_window, &pw, &ph);

    RendererDesc desc;
    desc.surface.sdlWindow = m_window;
#if defined(RENDERER_BACKEND_METAL)
    desc.surface.metalLayer = SDL_Metal_GetLayer(static_cast<SDL_MetalView>(m_metalView));
#endif
    desc.width = static_cast<u32>(pw);
    desc.height = static_cast<u32>(ph);
    desc.vsync = m_options.vsync;
    desc.gpuValidation = m_options.gpuValidation;
    if (!m_renderer.init(desc)) {
        LOG_ERROR("renderer init failed");
        return false;
    }

    if (m_options.benchmark) {
        m_benchmark.begin(m_options);
        m_benchmark.setMeta("device", m_renderer.deviceName());
        m_benchmark.setMeta("drawable_pixels", std::to_string(pw) + "x" + std::to_string(ph));
    } else {
        m_shaderWatcher.watch(RENDERER_SHADER_DIR, {".metal", ".slang", ".hlsl", ".h"},
                              [this](const std::filesystem::path& file) { m_renderer.onShaderChanged(file); });
    }
    return true;
}

bool App::initWindow()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        LOG_ERROR("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | SDL_WINDOW_HIDDEN;
#if defined(RENDERER_BACKEND_METAL)
    flags |= SDL_WINDOW_METAL;
#else
    flags |= SDL_WINDOW_VULKAN;
#endif

    // --size is in window points; on a Retina display the drawable has 2x the
    // pixels. The benchmark records the real drawable size in pixels.
    m_window = SDL_CreateWindow("Renderer", static_cast<int>(m_options.width),
                                static_cast<int>(m_options.height), flags);
    if (!m_window) {
        LOG_ERROR("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }
    SDL_SetWindowPosition(m_window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

#if defined(RENDERER_BACKEND_METAL)
    // SDL creates an NSView backed by a CAMetalLayer; the backend sets the
    // layer's device and pixel format during Renderer::init.
    m_metalView = SDL_Metal_CreateView(m_window);
    if (!m_metalView) {
        LOG_ERROR("SDL_Metal_CreateView failed: %s", SDL_GetError());
        return false;
    }
#endif

    SDL_ShowWindow(m_window);
    return true;
}

bool App::pumpEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);
        switch (event.type) {
        case SDL_EVENT_QUIT:
            return false;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            if (event.window.windowID == SDL_GetWindowID(m_window))
                return false;
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            m_renderer.resize(static_cast<u32>(event.window.data1), static_cast<u32>(event.window.data2));
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.key == SDLK_ESCAPE)
                return false;
            break;
        default:
            break;
        }
    }
    return true;
}

int App::run()
{
    const f64 ticksToMs = 1000.0 / static_cast<f64>(SDL_GetPerformanceFrequency());
    const u64 startTicks = SDL_GetPerformanceCounter();
    u64 lastTicks = startTicks;

    while (pumpEvents()) {
        if (SDL_GetWindowFlags(m_window) & SDL_WINDOW_MINIMIZED) {
            SDL_Delay(10);
            continue;
        }

        const u64 now = SDL_GetPerformanceCounter();
        m_cpuFrameMs = static_cast<f64>(now - lastTicks) * ticksToMs;
        lastTicks = now;

        m_shaderWatcher.poll();

        FrameInput frame;
        frame.timeSeconds = static_cast<f64>(now - startTicks) * ticksToMs / 1000.0;
        frame.deltaSeconds = m_cpuFrameMs / 1000.0;
        frame.frameNumber = m_frameNumber++;

        if (m_renderer.supportsImGui()) {
            // Order follows the official ImGui examples: renderer backend
            // first, then the platform backend, then ImGui itself.
            m_renderer.beginImGuiFrame();
            ImGui_ImplSDL3_NewFrame();
            ImGui::NewFrame();
            drawStatsWindow();
            ImGui::Render();
            frame.imgui = ImGui::GetDrawData();
        }

        m_renderer.render(frame);

        if (m_benchmark.active()) {
            m_benchmark.recordFrame(m_cpuFrameMs, m_renderer.gpuTimings());
            if (m_benchmark.finished())
                return m_benchmark.write() ? 0 : 1;
        }
    }
    return 0;
}

void App::drawStatsWindow()
{
    ImGui::SetNextWindowPos(ImVec2(10, 10), ImGuiCond_FirstUseEver);
    ImGui::Begin("Stats", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("%s", m_renderer.deviceName());
    ImGui::Text("CPU frame %.2f ms", m_cpuFrameMs);
    for (const PassTiming& p : m_renderer.gpuTimings())
        ImGui::Text("%-20s %.3f ms", p.name.c_str(), p.gpuMs);
    ImGui::End();
}

void App::shutdown()
{
    m_renderer.shutdown();
    if (ImGui::GetCurrentContext()) {
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }
#if defined(RENDERER_BACKEND_METAL)
    if (m_metalView)
        SDL_Metal_DestroyView(static_cast<SDL_MetalView>(m_metalView));
#endif
    if (m_window)
        SDL_DestroyWindow(m_window);
    SDL_Quit();
}
