#pragma once
#include <optional>

#include "BlendState.h"
#include "DepthStencilState.h"
#include "RasterizerState.h"

struct PipelineStateOverride
{
    std::optional<RasterizerStateOverride> rasterizerOverride;
    std::optional<DepthStencilStateOverride> depthStencilOverride;
    std::optional<BlendStateOverride> blendOverride;

    [[nodiscard]] bool hasOverrides() const noexcept
    {
        return
            (rasterizerOverride && rasterizerOverride->hasOverrides()) ||
            (blendOverride && blendOverride->hasOverrides()) ||
            (depthStencilOverride && depthStencilOverride->hasOverrides());
    }

    bool operator==(const PipelineStateOverride&) const = default;
};