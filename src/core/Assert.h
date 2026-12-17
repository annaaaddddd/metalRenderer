#pragma once

#include "core/Log.h"

// ASSERT: checked in debug builds only. Use for programmer errors.
// VERIFY: always checked. Use for conditions that depend on the machine or
//         the driver (device creation, allocation failures, ...).

#define RENDERER_BREAK() __builtin_debugtrap()

#define VERIFY(cond, ...)                                                   \
    do {                                                                    \
        if (!(cond)) {                                                      \
            LOG_ERROR("check failed: %s", #cond);                           \
            __VA_OPT__(LOG_ERROR(__VA_ARGS__);)                             \
            RENDERER_BREAK();                                               \
        }                                                                   \
    } while (0)

#ifdef RENDERER_DEBUG
#define ASSERT(cond, ...) VERIFY(cond __VA_OPT__(, ) __VA_ARGS__)
#else
#define ASSERT(cond, ...) ((void)0)
#endif
