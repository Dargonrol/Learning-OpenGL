#include "GLStateCache.h"

#include "core/OpenGL.h"
#include "core/Util.h"

void GLStateCache::Apply(const PipelineState& state)
{
    if (!valid || currentState.rasterizer != state.rasterizer)
        ApplyRasterizerState(state.rasterizer);
    if (!valid || currentState.depthStencil != state.depthStencil)
        ApplyDepthStencilState(state.depthStencil);
    if (!valid || currentState.blend != state.blend)
        ApplyBlendState(state.blend);

    currentState = state;
    valid = true;
}

void GLStateCache::Invalidate()
{
    valid = false;
}

void GLStateCache::ApplyRasterizerState(const RasterizerState& state)
{
    if (state.cullingEnabled)
        {GLCall(glEnable(GL_CULL_FACE));}
    else
        {GLCall(glDisable(GL_CULL_FACE));}

    switch (state.cullMode)
    {
    case CullMode::FRONT:
        GLCall(glCullFace(GL_FRONT));
        break;
    case CullMode::BACK:
        GLCall(glCullFace(GL_BACK));
        break;
    case CullMode::FRONT_AND_BACK:
        GLCall(glCullFace(GL_FRONT_AND_BACK));
        break;
    }

    switch (state.frontFace)
    {
    case FrontFace::CLOCKWISE:
        GLCall(glFrontFace(GL_CW));
        break;
    case FrontFace::COUNTER_CLOCKWISE:
        GLCall(glFrontFace(GL_CCW));
        break;
    }

    switch (state.polygonMode)
    {
    case PolygonMode::SOLID:
        GLCall(glPolygonMode(GL_FRONT_AND_BACK, GL_FILL));
        break;
    case PolygonMode::WIREFRAME:
        GLCall(glPolygonMode(GL_FRONT_AND_BACK, GL_LINE));
        break;
    case PolygonMode::POINT:
        GLCall(glPolygonMode(GL_FRONT_AND_BACK, GL_POINT));
        break;
    }

    // point size? from vertex shader? vs from host API
    GLCall(glPointSize(state.pointSize));
}

void GLStateCache::ApplyDepthStencilState(const DepthStencilState& state)
{
    if (state.depthTestEnabled)
        {GLCall(glEnable(GL_DEPTH_TEST));}
    else
        {GLCall(glDisable(GL_DEPTH_TEST));}

    if (state.stencilTestEnabled)
        {GLCall(glEnable(GL_STENCIL_TEST));}
    else
        {GLCall(glDisable(GL_STENCIL_TEST));}

    if (state.depthWriteEnabled)
        {GLCall(glDepthMask(GL_TRUE));}
    else
        {GLCall(glDepthMask(GL_FALSE));}

    switch (state.depthFunction)
    {
    case DepthFunction::NEVER:
        GLCall(glDepthFunc(GL_NEVER));
        break;
    case DepthFunction::LESS:
        GLCall(glDepthFunc(GL_LESS));
        break;
    case DepthFunction::EQUAL:
        GLCall(glDepthFunc(GL_EQUAL));
        break;
    case DepthFunction::LESS_EQUAL:
        GLCall(glDepthFunc(GL_LEQUAL));
        break;
    case DepthFunction::GREATER:
        GLCall(glDepthFunc(GL_GREATER));
        break;
    case DepthFunction::NOT_EQUAL:
        GLCall(glDepthFunc(GL_NOTEQUAL));
        break;
    case DepthFunction::GREATER_EQUAL:
        GLCall(glDepthFunc(GL_GEQUAL));
        break;
    case DepthFunction::ALWAYS:
        GLCall(glDepthFunc(GL_ALWAYS));
        break;
    }

}

void GLStateCache::ApplyBlendState(const BlendState& state)
{
    if (state.blendingEnabled)
        {GLCall(glEnable(GL_BLEND));}
    else
    {
        GLCall(glDisable(GL_BLEND));
        return;
    }

    GLCall(glBlendFuncSeparate(
        GetGLEnumFromBlendFactor(state.sourceRGB),
        GetGLEnumFromBlendFactor(state.destinationRGB),
        GetGLEnumFromBlendFactor(state.sourceAlpha),
        GetGLEnumFromBlendFactor(state.destinationAlpha)
        ));

    GLCall(glBlendEquationSeparate(
        GetGLEnumFromBlendEquation(state.equationRGB),
        GetGLEnumFromBlendEquation(state.equationAlpha)
        ));
}

unsigned int GLStateCache::GetGLEnumFromBlendFactor(const BlendFactor factor)
{
    switch (factor)
    {
    case BlendFactor::ZERO:
        return GL_ZERO;
    case BlendFactor::ONE:
        return GL_ONE;
    case BlendFactor::SRC_ALPHA:
        return GL_SRC_ALPHA;
    case BlendFactor::ONE_MINUS_SRC_ALPHA:
        return GL_ONE_MINUS_SRC_ALPHA;
    case BlendFactor::DST_ALPHA:
        return GL_DST_ALPHA;
    case BlendFactor::ONE_MINUS_DST_ALPHA:
        return GL_ONE_MINUS_DST_ALPHA;
    }
    return GL_ZERO;
}

unsigned int GLStateCache::GetGLEnumFromBlendEquation(const BlendEquation equation)
{
    switch (equation)
    {
    case BlendEquation::ADD:
        return GL_FUNC_ADD;
    case BlendEquation::SUBTRACT:
        return GL_FUNC_SUBTRACT;
    case BlendEquation::REVERSE_SUBTRACT:
        return GL_FUNC_REVERSE_SUBTRACT;
    case BlendEquation::MIN:
        return GL_MIN;
    case BlendEquation::MAX:
        return GL_MAX;
    }
    return GL_FUNC_ADD;
}
