#include "Scene_Simple3D.h"

#include "imgui.h"
#include "core/Application.h"
#include "core/OpenGL.h"

#include "sandbox/Scene_Menu.h"
#include "core/Util.h"
#include "../../renderer/shader/Shader.h"
#include "../../renderer/resources/VertexBufferLayout.h"
#include "../../renderer/resources/IndexBuffer.h"
#include "../../renderer/resources/Texture.h"
#include "../../renderer/resources/VertexArray.h"
#include "../../renderer/resources/VertexBuffer.h"
#include "core/SceneManager.h"
#include "renderer/Renderer.h"
#include "scene/Camera.h"
#include "glm/gtc/type_ptr.hpp"
#include "../../renderer/shader/ShaderLoader.h"

namespace Scene
{
    Scene_Simple3D::Scene_Simple3D() = default;
    Scene_Simple3D::~Scene_Simple3D() = default;

    int Scene_Simple3D::Init()
    {
        auto shaderOpt = ShaderLoader::FromFiles({
            .vs = BASE_PATH / "resources/shaders/Simple3D/Simple3D_VERT.shader",
            .fs = BASE_PATH / "resources/shaders/Simple3D/Simple3D_FRAG.shader"
        });
        if (shaderOpt)
            m_shader = std::make_unique<Shader>(std::move(*shaderOpt));
        else
            return -1;

        m_shader->Bind();

        float vertices[] = {
            -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

            -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

            -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

             0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,

            -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
        };
        unsigned int indices[] = {
            0, 1, 3, // first triangle
            1, 2, 3  // second triangle
        };

        m_vb = std::make_unique<VertexBuffer>(vertices, 6 * 6 * 5 * sizeof(float));
        m_vb->Bind();

        VertexBufferLayout layout;
        layout.Push<float>(3);
        layout.Push<float>(2);

        m_va = std::make_unique<VertexArray>();
        m_va->AddBuffer(*m_vb, layout);

        m_ib = std::make_unique<IndexBuffer>(indices, 6);
        m_ib->Bind();

        m_shader->Bind();
        m_tex1 = std::make_unique<Texture>(BASE_PATH / "resources/textures/base.png");
        m_tex1->Bind(0);
        m_shader->SetUniform1i("u_Texture1", 0);

        m_tex2 = std::make_unique<Texture>(BASE_PATH / "resources/textures/Nian.png");
        m_tex2->Bind(1);
        m_shader->SetUniform1i("u_Texture2", 1);

        for(auto& i : m_model)
        {
            i = {1.0f};
        }

        Renderer* renderer = &sm_->GetRenderer();
        m_camera = std::make_unique<Camera>();
        m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(renderer->app.GetWindowWidth()) / static_cast<float>(renderer->app.GetWindowHeight()), 0.1f, 100.0f);

        m_radius = 10.0f;
        m_speed = 0.5f;
        m_time = 0.0f;
        m_camX = 0.0f;
        m_camZ = 0.0f;
        m_angle = 0.0f;

        m_camera->SetMode(CameraMode::ORBIT);

        return 0;
    }

    void Scene_Simple3D::Update(float deltaTime)
    {
        GLFWwindow* window = &sm_->GetRenderer().GetWindow();
        int keyState = glfwGetKey(window, GLFW_KEY_ESCAPE);

        if (keyState == GLFW_PRESS) {
            sm_->SetScene<Scene_Menu>();
            return;
        }

        for(unsigned int i = 0; i < 10; i++)
        {
            m_model[i] = glm::mat4(1.0f);
            m_model[i] = glm::translate(m_model[i], cubePositions[i]);
            rotationAngles[i] += 20.0f * (i + 0.5) * deltaTime;
            m_model[i] = glm::rotate(m_model[i], glm::radians(rotationAngles[i]), glm::vec3(1.0f, 0.3f, 0.5f));
        }

        m_angle = m_time * m_speed;
        m_camX = std::sin(m_angle) * m_radius;
        m_camZ = std::cos(m_angle) * m_radius;

        m_camera->SetPosition({m_camX, 0.0, m_camZ});
        m_camera->Update(deltaTime);
        m_time += deltaTime;
    }

    void Scene_Simple3D::Render()
    {
        m_shader->Bind();
        m_shader->SetUniformMat4f("u_view", m_camera->GetViewMatrix());
        m_shader->SetUniformMat4f("u_proj", m_proj);

        for(const auto & i : m_model)
        {
            m_shader->SetUniformMat4f("u_model", i);
            //renderer.Draw(*m_va, *m_shader, 36); // will eventually be va, ib, material
            m_shader->Bind();
            m_va->Bind();
            GLCall(glDrawArrays(GL_TRIANGLES, 0, 36));
        }
    }

    void Scene_Simple3D::ImGuiRender()
    {
        ImGui::Begin("Camera Control");
        if (ImGui::Button("back"))
            sm_->SetScene("Menu");
        ImGui::SliderFloat("Speed", &m_speed, -10.0f, 10.0f);
        ImGui::SliderFloat("Radius", &m_radius, -20.0f, 20.0f);
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        ImGui::End();
    }

    void Scene_Simple3D::OnEnter()
    {
        m_shader->Bind();
        m_tex1->Bind(0);
        m_tex2->Bind(1);
        GLCall(glEnable(GL_DEPTH_TEST));
    }

    void Scene_Simple3D::OnLeave()
    {
        m_tex1->Unbind();
        m_tex2->Unbind();
        m_shader->Unbind();
        GLCall(glDisable(GL_DEPTH_TEST));
    }

    void Scene_Simple3D::OnResize(int width, int height)
    {
        m_proj = glm::perspective(glm::radians(45.0f), static_cast<float>(width) / static_cast<float>(height), 0.1f, 100.0f);
        m_shader->SetUniformMat4f("u_proj", m_proj);
    }
}
