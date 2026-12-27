#pragma once
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

struct RenderContext
{
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::vec3 viewPos;

    // expand in the future
};
