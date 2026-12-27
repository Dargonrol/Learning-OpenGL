#pragma once

#include <glm/fwd.hpp>

#include "core/AssetPool.h"


struct RenderCommand
{
    uint64_t sortKey = 0;

    unsigned int vertexArrayID = 0;
    Handle shaderHandle{0,0};
    Handle materialHandle{0, 0};

    glm::mat4 modelMatrix{1.0f};
    float distanceFromCamera = 0.0f;

    uint32_t indexCount = 0;
    uint32_t firstIndex = 0;
    int32_t baseVertex = 0;
    uint32_t instanceCount = 1;

    PipelineStateOverride override{};
    PolygonMode rasterMode = PolygonMode::SOLID;
};
