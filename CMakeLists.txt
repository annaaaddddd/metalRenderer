cmake_minimum_required(VERSION 3.28)

# Working name; rename once the project has a real name.
project(Renderer LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJCXX)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Backends. Metal is the only one until February; Vulkan joins on the PC.
# ---------------------------------------------------------------------------
if(APPLE)
    option(RENDERER_BACKEND_METAL "Build the Metal 4 backend" ON)
else()
    set(RENDERER_BACKEND_METAL OFF)
endif()
option(RENDERER_BACKEND_VULKAN "Build the Vulkan backend" OFF)

if(NOT RENDERER_BACKEND_METAL AND NOT RENDERER_BACKEND_VULKAN)
    message(FATAL_ERROR "Enable at least one backend (RENDERER_BACKEND_METAL or RENDERER_BACKEND_VULKAN).")
endif()

add_subdirectory(external)

# ---------------------------------------------------------------------------
# Build metadata baked into benchmark CSVs, so every number can be traced
# back to the exact commit that produced it. Regenerated on every build.
# ---------------------------------------------------------------------------
set(RENDERER_GENERATED_DIR ${CMAKE_BINARY_DIR}/generated)
add_custom_target(git_hash
    COMMAND ${CMAKE_COMMAND}
        -DSOURCE_DIR=${CMAKE_SOURCE_DIR}
        -DOUTPUT=${RENDERER_GENERATED_DIR}/GitHash.h
        -P ${CMAKE_SOURCE_DIR}/cmake/GitHash.cmake
    BYPRODUCTS ${RENDERER_GENERATED_DIR}/GitHash.h
    COMMENT "Updating git hash")

add_subdirectory(src)
