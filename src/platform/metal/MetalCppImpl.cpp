// The one translation unit that instantiates metal-cpp's selector and class
// symbols, as the metal-cpp README prescribes. Every other file just includes
// the headers.

#define NS_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION

#include <Foundation/Foundation.hpp>
#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>
