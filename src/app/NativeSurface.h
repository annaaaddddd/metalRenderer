#pragma once

// What the platform layer hands to the renderer so it can present.
// Only the handles for the backend being built are filled in.
struct NativeSurface {
    void* metalLayer = nullptr; // CAMetalLayer* (cast to CA::MetalLayer* in the Metal backend)
    void* sdlWindow = nullptr;  // SDL_Window*, for SDL_Vulkan_CreateSurface later
};
