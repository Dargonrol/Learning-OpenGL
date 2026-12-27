#pragma once
#include <concepts>
#include <vector>

#include "backends/OpenGL/GLStateCache.h"
#include "resources/VertexArray.h"
#include "core/AssetPool.h"
#include "commands/Submissions.h"
#include "commands/RenderCommand.h"
#include "pipeline/RenderContext.h"
#include "renderer/pipeline/RenderPipeline.h"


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
    Renderer(ResourceManager& resource_manager, GLFWwindow* window, Core::Application& APP) : app(APP), window_(window), rm_(&resource_manager) {}
    ~Renderer() = default;

    void Init();
    void Shutdown();

    template<typename T>
    requires(std::derived_from<T, Submission>)
    void Submit(const T& submission, const PipelineStateOverride& stateOverride = {})
    {
        Enqueue(submission, stateOverride);
    }

    void Submit(const GameObject& obj, PipelineType passType, const PipelineStateOverride& stateOverride = {});

    void Execute(const RenderContext& renderContext, const std::vector<LightObject>& lights);

    void Clear();

    [[nodiscard]] GLFWwindow& GetWindow() const { return *window_; }

    void ImGui_BeginFrame() const;
    void ImGui_EndFrame() const;

    void InvalidateCache() { stateCache_.Invalidate(); }


public:
    Core::Application& app;

private:
    void ExecutePipeline(RenderPipeline& pipeline, const std::vector<LightObject>& lights);

    static uint64_t CalculateSortKey_Opaque(Handle shaderHandle, Handle materialHandle, float distanceToCamera, PolygonMode mode = PolygonMode::SOLID);
    static uint64_t CalculateSortKey_Transparent(Handle shaderHandle, Handle materialHandle, float distanceToCamera, PolygonMode mode = PolygonMode::SOLID);
    [[nodiscard]] static uint64_t GetSortKey(const RenderCommand& cmd, PipelineType passType, float distanceToCamera);
    [[nodiscard]] static uint32_t GetQuantizedDepth_20Bit(float distanceToCamera);
    void CreateSortKeys();

    void BindLights(const Shader& shader, const std::vector<LightObject>& lights) const;

    void Submit(const RenderCommand& cmd, PipelineType passType);
    void Enqueue(const MeshSubmission& submission, const PipelineStateOverride& stateOverride = {});
    void Enqueue(const TextSubmission& submission, const PipelineStateOverride& stateOverride = {});
    void Enqueue(const SpriteSubmission& submission, const PipelineStateOverride& stateOverride = {});
    void Enqueue(const InstancedSubmission& submission, const PipelineStateOverride& stateOverride = {});


private:
    GLFWwindow* window_ = nullptr;
    ResourceManager* rm_ = nullptr;

    unsigned int UBO_Camera_ = 0;

    Handle debugMaterialHandle_ = {0,0};
    Handle debugShaderHandle_ = {0,0};

    RenderContext renderContext_{};

    GLStateCache stateCache_{};

    RenderPipeline opaquePipeline_{RenderPipeline::CreateDefaultOpaqueState(), PipelineType::OPAQUE};
    RenderPipeline transparentPipeline_{RenderPipeline::CreateDefaultTransparentState(), PipelineType::TRANSPARENT};
};
