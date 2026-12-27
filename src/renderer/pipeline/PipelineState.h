#pragma once
#include "BlendState.h"
#include "DepthStencilState.h"
#include "RasterizerState.h"
#include "PipelineStateOverrides.h"

struct PipelineState
{
    RasterizerState rasterizer;
    DepthStencilState depthStencil;
    BlendState blend;

    bool operator==(const PipelineState&) const = default;
};


template<typename T>
constexpr void ApplyOverride(T& target, const std::optional<T>& value)
{
    if (value)
        target = *value;
}

[[nodiscard]] inline PipelineState ResolvePipelineState(const PipelineState& defaultState, const PipelineStateOverride& overrideState)
{
    if (!overrideState.hasOverrides())
        return defaultState;

    PipelineState newState = defaultState;

    // rasterizer override
    if (overrideState.rasterizerOverride) {
        const auto& o = *overrideState.rasterizerOverride;

        ApplyOverride(newState.rasterizer.cullingEnabled, o.cullingEnabled);
        ApplyOverride(newState.rasterizer.cullMode, o.cullMode);
        ApplyOverride(newState.rasterizer.frontFace, o.frontFace);
        ApplyOverride(newState.rasterizer.polygonMode, o.polygonMode);
        ApplyOverride(newState.rasterizer.pointSize, o.pointSize);
    }

    // depthStencil override
    if (overrideState.depthStencilOverride) {
        const auto& o = *overrideState.depthStencilOverride;

        ApplyOverride(newState.depthStencil.depthTestEnabled, o.depthTestEnabled);
        ApplyOverride(newState.depthStencil.depthWriteEnabled, o.depthWriteEnabled);
        ApplyOverride(newState.depthStencil.depthFunction, o.depthFunction);
        ApplyOverride(newState.depthStencil.stencilTestEnabled, o.stencilTestEnabled);
    }

    // blend override
    if (overrideState.blendOverride) {
        const auto& o = *overrideState.blendOverride;

        ApplyOverride(newState.blend.blendingEnabled, o.blendingEnabled);
        ApplyOverride(newState.blend.sourceRGB, o.sourceRGB);
        ApplyOverride(newState.blend.destinationRGB, o.destinationRGB);
        ApplyOverride(newState.blend.sourceAlpha, o.sourceAlpha);
        ApplyOverride(newState.blend.destinationAlpha, o.destinationAlpha);
        ApplyOverride(newState.blend.equationRGB, o.equationRGB);
        ApplyOverride(newState.blend.equationAlpha, o.equationAlpha);
    }

    return newState;
}