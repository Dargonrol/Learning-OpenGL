#pragma once

#include "VertexArray.h"
#include "core/AssetPool.h"
#include "glm/fwd.hpp"
#include "glm/mat4x4.hpp"
#include "Submissions.h"
#include "RenderCommand.h"


// fwd declares
namespace Core
{
    class Application;
}

class LightObject;
class Cube;
class GameObject;
class Model;
class Camera;
struct Mesh;
class ResourceManager;
class Object;
class IndexBuffer;
class Shader;
class GLFWwindow;
class VertexArray;
// end fwd declares

class Renderer
{
public:
    explicit Renderer(ResourceManager& resource_manager, GLFWwindow* window, Core::Application& APP) : app(APP), window_(window), rm_(&resource_manager) {}
    ~Renderer() = default;

    void Init();

    template<typename T>
    requires(std::derived_from<T, Submission>)
    void Submit(const T& submission)
    {
        Enqueue(submission);
    }

    void Submit(const GameObject& obj, RenderPassType passType, RasterizationMode rasterMode);

    void Execute(const glm::mat4& view, const glm::vec3& viewPos, const glm::mat4& proj, const std::vector<LightObject>& lights);

    void Clear();

    [[nodiscard]] GLFWwindow& GetWindow() const { return *window_; }

    void ImGui_BeginFrame() const;
    void ImGui_EndFrame() const;


public:
    Core::Application& app;

private:
    void ExecutePass_Shadow(const std::vector<LightObject>& lights);
    void ExecutePass_Opaque(const std::vector<LightObject>& lights);
    void ExecutePass_Transparent(const std::vector<LightObject>& lights);

    void SortQueue_Opaque();
    void SortQueue_Transparent();
    static uint64_t CalculateSortKey_Opaque(Handle shaderHandle, Handle materialHandle, float distanceToCamera, RasterizationMode mode = RasterizationMode::SOLID);
    static uint64_t CalculateSortKey_Transparent(Handle shaderHandle, Handle materialHandle, float distanceToCamera, RasterizationMode mode = RasterizationMode::SOLID);
    [[nodiscard]] static uint64_t GetSortKey(const RenderCommand& cmd, RenderPassType passType, float distanceToCamera);
    [[nodiscard]] static uint32_t GetQuantizedDepth_20Bit(float distanceToCamera);
    void CreateSortKeys();

    void BindLights(const Shader& shader, const std::vector<LightObject>& lights) const;

    void Submit(const RenderCommand& cmd, RenderPassType passType);
    void Enqueue(const MeshSubmission& submission);
    void Enqueue(const TextSubmission& submission);
    void Enqueue(const SpriteSubmission& submission);
    void Enqueue(const InstancedSubmission& submission);


private:
    GLFWwindow* window_ = nullptr;
    ResourceManager* rm_ = nullptr;

    std::vector<RenderCommand> commandQueue_Opaque_;
    std::vector<RenderCommand> commandQueue_Transparent_;
    std::vector<RenderCommand> commandQueue_Shadow_;

    unsigned int UBO_Camera_ = 0;

    Handle debugMaterialHandle = {0,0};
    Handle debugShaderHandle = {0,0};

    struct RenderContext
    {
        glm::mat4 viewMatrix;
        glm::mat4 projectionMatrix;
        glm::vec3 viewPos;
    } renderContext_{};

    RasterizationMode currentRasterMode_ = RasterizationMode::SOLID;
};
