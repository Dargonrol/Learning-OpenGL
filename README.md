## use without IDE
pending build instructions

## Clion
should just work

## Visual Studio
1. Open VS
2. Click **Open a local folder**
3. Select the Projects root folder
4. VS should detect the CMakePresets.json and configure everything.

## VS code
pending

## roadmap
1. **Milestone 1 | Renderer foundation**
   - [x] Clean up current renderer architecture. 
   - [x] Introduce PipelineState.
   - [x] Introduce RenderContext.
   - [x] Centralize GPU state changes.
   - [x] Introduce abstracted render Pipelines 
   - [ ] Implement debug labels and OpenGL error checking.\
   **Goal**: A more robust version of your existing forward renderer.
2. **Milestone 2 | Advanced OpenGL resources**
   - [ ] Framebuffer abstraction.
   - [ ] Renderbuffer abstraction.
   - [ ] Multiple color attachments.
   - [ ] Depth and stencil attachments.
   - [ ] Cubemap textures.
   - [ ] Texture formats and filtering.
   - [ ] Multisample framebuffers.\
   **Goal**: A reusable GPU resource system capable of supporting advanced techniques.
3. **Milestone 3 | Render pass architecture**
   - [ ] RenderPass interface.
   - [ ] Pass lifecycle.
   - [ ] Render targets per pass.
   - [ ] Pass-specific pipeline state.
   - [ ] Pass dependency management.
   - [ ] Forward and post-processing passes.\
     **Goal**: A configurable multi-pass renderer.
4. **Milestone 4 | Advanced OpenGL experiments**
   - [ ] Stencil testing.
   - [ ] Face culling.
   - [ ] Advanced blending.
   - [ ] Instanced rendering.
   - [ ] Cubemaps and environment mapping.
   - [ ] Anti-aliasing.
   - [ ] Advanced GLSL.\
     **Goal**: A collection of independent, reusable demonstrations.
5. **Milestone 5 | Advanced lighting**
   - [ ] Gamma correction.
   - [ ] Shadow mapping.
   - [ ] Normal mapping.
   - [ ] Parallax mapping.
   - [ ] HDR.
   - [ ] Bloom.
   - [ ] Tone mapping.\
     **Goal**: A sophisticated forward renderer with post-processing.
6. **Milestone 6 | Deferred rendering**
   - [ ] Multiple render targets.
   - [ ] G-buffer abstraction.
   - [ ] Geometry pass.
   - [ ] Deferred lighting.
   - [ ] SSAO.
   - [ ] Debug G-buffer visualization.\
     **Goal**: A second rendering pipeline alongside forward rendering.
7. **Milestone 7 | RenderGraph**
   - [ ] Resource handles.
   - [ ] Pass declarations.
   - [ ] Read/write dependencies.
   - [ ] Dependency sorting.
   - [ ] Resource lifetime tracking.
   - [ ] Framebuffer allocation and reuse.\
     **Goal**: A graph-driven rendering pipeline.
8. **Milestone 8 | PBR**
   - [ ] Cook-Torrance BRDF.
   - [ ] GGX distribution.
   - [ ] Fresnel.
   - [ ] Geometry function.
   - [ ] Metallic-roughness materials.
   - [ ] Irradiance maps.
   - [ ] Prefiltered environment maps.
   - [ ] BRDF LUT.\
     **Goal**: A complete physically based forward renderer with IBL.


### architecutre?
```
renderer/
│
├── Renderer.h / .cpp
│
├── API/
│   ├── RenderDevice.h
│   ├── RenderCapabilities.h
│   └── RenderTypes.h
│
├── Resources/
│   ├── Buffer.h
│   ├── VertexBuffer.h / .cpp
│   ├── IndexBuffer.h / .cpp
│   ├── VertexArray.h / .cpp
│   ├── Texture.h / .cpp
│   ├── Framebuffer.h / .cpp
│   └── Renderbuffer.h / .cpp
│
├── Shaders/
│   ├── Shader.h / .cpp
│   ├── ShaderLoader.h / .cpp
│   ├── ShaderProgram.h
│   └── ShaderReflection.h
│
├── Materials/
│   ├── Material.h / .cpp
│   ├── MaterialInstance.h
│   └── MaterialProperties.h
│
├── Pipeline/
│   ├── PipelineState.h
│   ├── BlendState.h
│   ├── DepthStencilState.h
│   ├── RasterizerState.h
│   └── SamplerState.h
│
├── Commands/
│   ├── RenderCommand.h
│   ├── Submissions.h
│   └── RenderQueue.h
│
├── Passes/
│   ├── RenderPass.h
│   ├── ShadowPass.h
│   ├── GeometryPass.h
│   ├── ForwardPass.h
│   ├── TransparentPass.h
│   └── PostProcessPass.h
│
├── Graph/
│   ├── RenderGraph.h
│   ├── RenderGraphNode.h
│   └── RenderGraphResource.h
│
└── OpenGL/
├── GLRenderDevice.h / .cpp
├── GLStateCache.h / .cpp
├── GLBuffer.h / .cpp
├── GLTexture.h / .cpp
├── GLFramebuffer.h / .cpp
└── GLDebug.h
```