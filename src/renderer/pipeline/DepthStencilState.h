#pragma once

#include <optional>

enum class DepthFunction
{
    NEVER,
    LESS,
    EQUAL,
    LESS_EQUAL,
    GREATER,
    NOT_EQUAL,
    GREATER_EQUAL,
    ALWAYS
};

struct DepthStencilState
{
    bool depthTestEnabled = true;
    bool depthWriteEnabled = true;
    DepthFunction depthFunction = DepthFunction::LESS;

    bool stencilTestEnabled = false;

    bool operator==(const DepthStencilState&) const = default;
};

struct DepthStencilStateOverride
{
    std::optional<bool> depthTestEnabled{};
    std::optional<bool> depthWriteEnabled{};
    std::optional<DepthFunction> depthFunction{};

    std::optional<bool> stencilTestEnabled{};

    [[nodiscard]] bool hasOverrides() const noexcept
    {
        return
            depthTestEnabled ||
            depthWriteEnabled ||
            depthFunction ||
            stencilTestEnabled;
    }

    bool operator==(const DepthStencilStateOverride&) const = default;
};