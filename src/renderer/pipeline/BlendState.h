#pragma once

#include <optional>

enum class BlendFactor
{
    ZERO,
    ONE,
    SRC_ALPHA,
    ONE_MINUS_SRC_ALPHA,
    DST_ALPHA,
    ONE_MINUS_DST_ALPHA
};

enum class BlendEquation
{
    ADD,
    SUBTRACT,
    REVERSE_SUBTRACT,
    MIN,
    MAX
};

struct BlendState
{
    bool blendingEnabled = false;

    BlendFactor sourceRGB = BlendFactor::SRC_ALPHA;
    BlendFactor destinationRGB = BlendFactor::ONE_MINUS_SRC_ALPHA;

    BlendFactor sourceAlpha = BlendFactor::ONE;
    BlendFactor destinationAlpha = BlendFactor::ZERO;

    BlendEquation equationRGB = BlendEquation::ADD;
    BlendEquation equationAlpha = BlendEquation::ADD;

    bool operator==(const BlendState&) const = default;
};

struct BlendStateOverride
{
    std::optional<bool> blendingEnabled{};

    std::optional<BlendFactor> sourceRGB{};
    std::optional<BlendFactor> destinationRGB{};

    std::optional<BlendFactor> sourceAlpha{};
    std::optional<BlendFactor> destinationAlpha{};

    std::optional<BlendEquation> equationRGB{};
    std::optional<BlendEquation> equationAlpha{};

    [[nodiscard]] bool hasOverrides() const noexcept
    {
        return
            blendingEnabled ||
            sourceRGB ||
            destinationRGB ||
            sourceAlpha ||
            destinationAlpha ||
            equationRGB ||
            equationAlpha;
    }

    bool operator==(const BlendStateOverride&) const = default;
};