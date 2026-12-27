#pragma once

#include <optional>

enum class PolygonMode
{
    SOLID = 0,
    WIREFRAME = 1,
    POINT = 2
};

enum class CullMode
{
    FRONT,
    BACK,
    FRONT_AND_BACK
};

enum class FrontFace
{
    CLOCKWISE,
    COUNTER_CLOCKWISE
};

struct RasterizerState
{
    bool cullingEnabled = false;
    CullMode cullMode = CullMode::BACK;

    FrontFace frontFace = FrontFace::COUNTER_CLOCKWISE;

    PolygonMode polygonMode = PolygonMode::SOLID;
    float pointSize = 1.0f;

    bool operator==(const RasterizerState&) const = default;
};

struct RasterizerStateOverride
{
    std::optional<bool> cullingEnabled{};
    std::optional<CullMode> cullMode{};

    std::optional<FrontFace> frontFace{};

    std::optional<PolygonMode> polygonMode{};
    std::optional<float> pointSize{};

    [[nodiscard]] bool hasOverrides() const noexcept
    {
        return
            cullingEnabled ||
            cullMode ||
            frontFace ||
            polygonMode ||
            pointSize;
    }

    bool operator==(const RasterizerStateOverride&) const = default;
};