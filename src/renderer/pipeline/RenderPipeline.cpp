#include "RenderPipeline.h"

#include "renderer/pipeline/PipelineState.h"

namespace {
    void SortCommandQueue_Opaque(std::vector<RenderCommand>& queue)
    {
        std::ranges::stable_sort(queue, [](const RenderCommand& a, const RenderCommand& b)
        {
            return a.sortKey < b.sortKey;
        });
    }

    void SortCommandQueue_Transparent(std::vector<RenderCommand>& queue)
    {
        std::ranges::stable_sort(queue, [](const RenderCommand& a, const RenderCommand& b)
        {
            return a.sortKey > b.sortKey;
        });
    }
}


void RenderPipeline::Submit(const RenderCommand& cmd)
{
    commandQueue_.push_back(cmd);
}

void RenderPipeline::SortQueue()
{
    switch (type_)
    {
    case PipelineType::OPAQUE:
        SortCommandQueue_Opaque(commandQueue_);
        break;
    case PipelineType::TRANSPARENT:
        SortCommandQueue_Transparent(commandQueue_);
        break;
    }
}

void RenderPipeline::Clear()
{
    commandQueue_.clear();
}

PipelineState& RenderPipeline::GetDefaultState()
{
    return defaultState_;
}

const PipelineState& RenderPipeline::GetDefaultState() const
{
    return defaultState_;
}

PipelineType RenderPipeline::GetType() const
{
    return type_;
}

std::vector<RenderCommand>& RenderPipeline::GetCommands()
{
    return commandQueue_;
}

const std::vector<RenderCommand>& RenderPipeline::GetCommands() const
{
    return commandQueue_;
}

PipelineState RenderPipeline::CreateDefaultOpaqueState()
{
    return {
        .rasterizer = {
            .cullingEnabled = true, .cullMode = CullMode::BACK, .frontFace = FrontFace::COUNTER_CLOCKWISE,
            .polygonMode = PolygonMode::SOLID, .pointSize = 1.0f
        },
        .depthStencil = {
            .depthTestEnabled = true, .depthWriteEnabled = true, .depthFunction = DepthFunction::LESS,
            .stencilTestEnabled = false
        },
        .blend = {.blendingEnabled = false}
    };
}

PipelineState RenderPipeline::CreateDefaultTransparentState()
{
    return {
        .rasterizer = {
            .cullingEnabled = true, .cullMode = CullMode::BACK, .frontFace = FrontFace::COUNTER_CLOCKWISE,
            .polygonMode = PolygonMode::SOLID, .pointSize = 1.0f
        },
        .depthStencil = {
            .depthTestEnabled = true, .depthWriteEnabled = false, .depthFunction = DepthFunction::LESS,
            .stencilTestEnabled = false
        },
        .blend = {
            .blendingEnabled = true, .sourceRGB = BlendFactor::SRC_ALPHA,
            .destinationRGB = BlendFactor::ONE_MINUS_SRC_ALPHA, .sourceAlpha = BlendFactor::ONE,
            .destinationAlpha = BlendFactor::ONE_MINUS_SRC_ALPHA, .equationRGB = BlendEquation::ADD,
            .equationAlpha = BlendEquation::ADD
        }
    };
}

