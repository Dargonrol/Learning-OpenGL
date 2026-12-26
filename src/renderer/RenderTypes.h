#pragma once

#include <cstdint>

enum class RasterizationMode : uint8_t
{
    SOLID = 0,
    WIREFRAME = 1,
    POINT = 2
};

enum class RenderPassType : uint8_t
{
    SHADOW= 0,
    OPAQUE = 1,
    TRANSPARENT = 2
};