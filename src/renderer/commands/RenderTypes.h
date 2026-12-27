#pragma once

#include <cstdint>

enum class RenderPassType : uint8_t
{
    SHADOW= 0,
    OPAQUE = 1,
    TRANSPARENT = 2
};