#pragma once
#include <glm/fwd.hpp>

#include "Renderer.h"
#include "RenderTypes.h"
#include "Submissions.h"

// fwd delcares
struct Handle;
// -----------

struct Submission{};

struct MeshSubmission : public Submission
{
    Handle mesh{0, 0};
    Handle material{0, 0};

    glm::mat4 transform{1.0f};
    RenderPassType passType = RenderPassType::OPAQUE;
    RasterizationMode rasterMode = RasterizationMode::SOLID;
};

struct TextSubmission : public Submission
{
    Handle font{0, 0};

    std::string text;

    glm::vec2 position{0.0f};

    float fontSize = 16.0f;

    glm::vec4 color{1.0f};

    int32_t layer = 0;
};

struct SpriteSubmission : public Submission
{
    Handle texture{0, 0};

    glm::vec2 pos{0.0f};
    glm::vec2 size{1.0f};

    glm::vec2 origin{0.5f, 0.5f};
    float rotation = 0.0f;

    glm::vec4 color{1.0f};
    glm::vec4 uvRect{0.0f, 0.0f, 1.0f, 1.0f};

    int32_t layer = 0;
};

struct InstancedSubmission : public Submission
{
    Handle mesh{0 ,0};
    Handle material{0, 0};

    std::vector<glm::mat4> transform;

    RenderPassType passType = RenderPassType::OPAQUE;
    RasterizationMode rasterMode = RasterizationMode::SOLID;
};


