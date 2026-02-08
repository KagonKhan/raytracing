#ifndef YARR_RENDERER_CAMERA
#define YARR_RENDERER_CAMERA
#include <iostream>
#include <glm/glm.hpp>
class Camera {
public:
  Camera(const glm::vec3 &position, const glm::vec3 &target,
         const glm::vec3 &up, float fov, float aspectRatio)
      : m_position(position), m_fov(fov), m_aspect(aspectRatio) {
    m_forward = glm::normalize(target - position);
    m_right = glm::normalize(glm::cross(m_forward, up));
    m_up = glm::normalize(glm::cross(m_right, m_forward));
  }

  void setPosition(const glm::vec3 &pos) { m_position = pos; }

  void lookAt(const glm::vec3 &target, const glm::vec3 &up) {
    m_forward = glm::normalize(target - m_position);
    m_right = glm::normalize(glm::cross(m_forward, up));
    m_up = glm::normalize(glm::cross(m_right, m_forward));
  }

    Ray generateRay(float u, float v) const {
    // u and v are in [-1, 1] (normalized screen coords)
    float scale = tan(glm::radians(m_fov * 0.5f));

    float px = (2.0f * u - 1.0f) * m_aspect * scale;
    float py = (1.0f - 2.0f * v) * scale; // flip y so image isn’t upside down

    glm::vec3 rayDir = glm::normalize(px * m_right + py * m_up + m_forward);
    return {m_position, rayDir};
  }


    void render() {
    ImGui::Begin("Camera");
      ImGui::SliderFloat("speed", &speed, 0, 100);
    ImGui::SliderFloat("sensitivy", &sensitivity, 0.000f, 1.0000f);

    

        if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_W)) { 
            m_position += m_forward * speed; 
        }
        if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_S)) {
          m_position -= m_forward * speed;
        }
        if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_A)) {
          m_position -= m_right * speed;
        }
        if (ImGui::IsKeyDown(ImGuiKey::ImGuiKey_D)) {
          m_position += m_right * speed;
        }

        auto delta = ImGui::GetMouseDragDelta();
        yaw += delta.x * sensitivity * 0.1;

        std::cout << delta.x << ", " << delta.y << std::endl;

        pitch += delta.y * sensitivity * 0.01;

        pitch = glm::clamp(pitch, glm::radians(-89.0f), glm::radians(89.0f));


        m_forward = glm::normalize(
            glm::vec3(cos(pitch) * cos(yaw),
            sin(pitch),
            cos(pitch) * sin(yaw))
        );
        m_right = glm::normalize(glm::cross(m_forward, glm::vec3(0, 1, 0)));
        m_up = glm::normalize(glm::cross(m_right, m_forward));

    ImGui::End();
    }
private:
  glm::vec3 m_position;
  glm::vec3 m_forward;
  glm::vec3 m_right;
  glm::vec3 m_up;

  float m_fov;    // in degrees
  float m_aspect; // width / height

  float yaw {0};   // rotation around Y axis
  float pitch {0}; // rotation around X axis
  float speed {1};
  float sensitivity = 0.002f;
};

#endif //YARR_RENDERER_CAMERA
