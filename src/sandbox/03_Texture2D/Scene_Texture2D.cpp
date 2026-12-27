#include "Scene_Texture2D.h"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <core/OpenGL.h>

#include "imgui.h"
#include "../Scene_Menu.h"
#include "core/Application.h"
#include "core/SceneManager.h"
#include "core/Util.h"
#include "renderer/Renderer.h"
#include "../../renderer/resources/VertexArray.h"
#include "../../renderer/resources/VertexBufferLayout.h"
#include "../../renderer/resources/VertexBuffer.h"
#include "../../renderer/resources/IndexBuffer.h"
#include "../../renderer/shader/Shader.h"
#include "../../renderer/shader/ShaderLoader.h"
#include "../../renderer/resources/Texture.h"


namespace Scene
{
    using std::literals::operator ""sv;

    Scene_Texture2D::Scene_Texture2D() : va(nullptr), ib(nullptr), vb(nullptr), texture(nullptr),
                                         shader(nullptr) {}

    Scene_Texture2D::~Scene_Texture2D() = default;

    int Scene_Texture2D::Init()
    {
        float vertices[] = {
            -50.0f, -50.0f, 0.0f, 0.0f,
             50.0f, -50.0f, 1.0f, 0.0f,
             50.0f,  50.0f, 1.0f, 1.0f,
            -50.0f,  50.0f, 0.0f, 1.0f
        };

        unsigned int indices[] = {
            0, 1, 2,
            2, 3, 0
        };

        vb = std::make_unique<VertexBuffer>(vertices, 4 * 4 * sizeof(float));
        vb->Bind();

        VertexBufferLayout layout;
        layout.Push<float>(2);
        layout.Push<float>(2);
        va = std::make_unique<VertexArray>();
        va->AddBuffer(*vb, layout);

        ib = std::make_unique<IndexBuffer>(indices, 6);
        ib->Bind();

        proj = glm::ortho(0.0f, (float)sm_->GetRenderer().app.GetWindowWidth(), 0.0f, (float)sm_->GetRenderer().app.GetWindowHeight(), -1.0f, 1.0f);
        view = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));

        auto shaderOpt = ShaderLoader::FromFiles({
            .vs = BASE_PATH / "resources/shaders/Basic/basic_VERT.shader",
            .fs = BASE_PATH / "resources/shaders/Basic/basic_FRAG.shader"
        });
        if (shaderOpt)
            shader = std::make_unique<Shader>(std::move(*shaderOpt));
        else
            return -1;

        shader->Bind();
        shader->SetUniform4f("u_Color", 1.0f, 0.5f, 0.5f, 1.0f);

        texture = std::make_unique<Texture>(BASE_PATH / "resources/textures/Nian.png");
        texture->Bind(0);
        shader->SetUniform1i("u_Texture", 0);

        return 0;
    }

    void Scene_Texture2D::Update(float deltaTime)
    {
        if (r > 1.0f) inc = -0.05f;
        else if (r < 0.0f) inc = 0.05f;
        r += inc;

        GLFWwindow* window = &sm_->GetRenderer().GetWindow();

        int keyState = glfwGetKey(window, GLFW_KEY_ESCAPE);

        if (keyState == GLFW_PRESS) {
            sm_->SetScene<Scene_Menu>();
        }
    }

    void Scene_Texture2D::Render()
    {
        if (!sm_) return;

        shader->Bind();
        {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), translationA);
            glm::mat4 mvp = proj * view * model;
            shader->SetUniformMat4f("u_MVP", mvp);
            //renderer.Draw(*va, *ib, *shader); // will eventually be va, ib, material
            shader->Bind();
            va->Bind();
            GLCall(glDrawElements(GL_TRIANGLES, ib->GetCount(), GL_UNSIGNED_INT, nullptr));
        }

        {
            glm::mat4 model = glm::translate(glm::mat4(1.0f), translationB);
            glm::mat4 mvp = proj * view * model;
            shader->SetUniformMat4f("u_MVP", mvp);
            //renderer.Draw(*va, *ib, *shader); // will eventually be va, ib, material
            shader->Bind();
            va->Bind();
            GLCall(glDrawElements(GL_TRIANGLES, ib->GetCount(), GL_UNSIGNED_INT, nullptr));
        }
    }

    void Scene_Texture2D::ImGuiRender()
    {
        ImGui::Begin("Texture2D Test");
        if (ImGui::Button("back"))
            sm_->SetScene("Menu");
        ImGui::SliderFloat3("TranslationA", &translationA.x, 0.0f, 960.0f);
        ImGui::SliderFloat3("TranslationB", &translationB.x, 0.0f, 960.0f);
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
        ImGui::End();
    }

    void Scene_Texture2D::OnEnter()
    {
        sm_->GetRenderer().app.SetTitle("Texture 2D test"sv);
        shader->Bind();
        texture->Bind(0);
    }

    void Scene_Texture2D::OnLeave()
    {
        texture->Unbind();
        shader->Unbind();
    }
}
