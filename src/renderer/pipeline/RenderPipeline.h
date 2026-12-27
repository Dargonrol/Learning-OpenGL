#pragma once
#include <vector>

#include "PipelineState.h"
#include "renderer/commands/RenderCommand.h"

enum class PipelineType
{
    OPAQUE,
    TRANSPARENT
    // shadow in the future
};

// TODO: Maybe eventually make the type known at compile time with templates...
class RenderPipeline
{
public:
    explicit RenderPipeline(const PipelineState& defaultState, const PipelineType type) : defaultState_(defaultState), type_(type) {}
    ~RenderPipeline() = default;

    void Submit(const RenderCommand& cmd);
    void SortQueue();
    void Clear();

    [[nodiscard]] PipelineState& GetDefaultState();
    [[nodiscard]] const PipelineState& GetDefaultState() const;

    [[nodiscard]] PipelineType GetType() const;

    [[nodiscard]] std::vector<RenderCommand>& GetCommands();
    [[nodiscard]] const std::vector<RenderCommand>& GetCommands() const;

    static PipelineState CreateDefaultOpaqueState();
    static PipelineState CreateDefaultTransparentState();

private:
    PipelineState defaultState_;
    const PipelineType type_;
    std::vector<RenderCommand> commandQueue_{};
};

