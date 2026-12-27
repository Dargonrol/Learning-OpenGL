#pragma once
#include "renderer/pipeline/PipelineState.h"

class GLStateCache
{
public:
    GLStateCache() = default;
    ~GLStateCache() = default;

    void Apply(const PipelineState& state);
    void Invalidate();


private:
    void ApplyRasterizerState(const RasterizerState& state);
    void ApplyDepthStencilState(const DepthStencilState& state);
    void ApplyBlendState(const BlendState& state);

    [[nodiscard]] static unsigned int GetGLEnumFromBlendFactor(BlendFactor factor);
    [[nodiscard]] static unsigned int GetGLEnumFromBlendEquation(BlendEquation equation);

private:
    PipelineState currentState{};
    bool valid = false;
};
