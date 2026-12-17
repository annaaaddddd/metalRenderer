# Third-party code, pinned as git submodules. Nothing here is edited by hand.

# --- SDL3: window, input, Metal view / Vulkan surface -----------------------
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(SDL EXCLUDE_FROM_ALL)

# --- Dear ImGui: core + SDL3 platform backend -------------------------------
# The renderer side of ImGui is written on top of our own RHI later, so only
# the platform backend is built here.
add_library(imgui STATIC
    imgui/imgui.cpp
    imgui/imgui_demo.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_sdl3.cpp)
target_include_directories(imgui SYSTEM PUBLIC imgui imgui/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3-static)

# --- metal-cpp: header-only C++ bindings for Metal 4 ------------------------
if(RENDERER_BACKEND_METAL)
    add_library(metal_cpp INTERFACE)
    target_include_directories(metal_cpp SYSTEM INTERFACE metal-cpp)
    target_link_libraries(metal_cpp INTERFACE
        "-framework Foundation"
        "-framework Metal"
        "-framework QuartzCore")
endif()
