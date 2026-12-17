add_executable(renderer
    main.cpp
    app/App.cpp
    bench/Benchmark.cpp
    core/CommandLine.cpp
    core/FileWatcher.cpp
    core/Log.cpp
    renderer/Renderer.cpp)

target_include_directories(renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${RENDERER_GENERATED_DIR})
target_link_libraries(renderer PRIVATE imgui) # imgui re-exports SDL3::SDL3-static
add_dependencies(renderer git_hash)

target_compile_definitions(renderer PRIVATE
    RENDERER_SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders"
    RENDERER_ASSET_DIR="${CMAKE_SOURCE_DIR}/assets"
    $<$<CONFIG:Debug>:RENDERER_DEBUG=1>)

# C-style C++: no exceptions anywhere in our code. Standard-library calls that
# can throw are used through their error_code overloads instead.
target_compile_options(renderer PRIVATE
    -Wall -Wextra -Wpedantic -Wshadow
    -fno-exceptions)

if(RENDERER_BACKEND_METAL)
    target_sources(renderer PRIVATE platform/metal/MetalCppImpl.cpp)
    target_link_libraries(renderer PRIVATE metal_cpp)
    target_compile_definitions(renderer PRIVATE RENDERER_BACKEND_METAL=1)
    # Your Metal 4 backend sources go here, e.g.
    #   target_sources(renderer PRIVATE rhi/metal/MetalDevice.cpp ...)
endif()

if(RENDERER_BACKEND_VULKAN)
    target_compile_definitions(renderer PRIVATE RENDERER_BACKEND_VULKAN=1)
    # Vulkan backend sources join in February.
endif()
