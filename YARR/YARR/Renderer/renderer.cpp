#include "renderer.hpp"

#include "imgui.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <stdlib.h>

#include <algorithm>
#include <cmath>

void Renderer::update() {
  Sphere s{{0, 0, 0}, 5};

  for (int x = 0; x < 1920; ++x) {
    for (int y = 0; y < 1080; ++y) {
      float u = (x + 0.5) / 1920;
      float v = (y + 0.5) / 1080;
     
      
      Ray r = c.generateRay(u, v);
      float tHit;
      glm::vec3 normal;
      glm::vec3 color;
      if (intersectSphere(r, s, tHit, normal))
        color = shadeNormal(normal);
      else {
        // Background: gradient (sky)
        glm::vec3 unitDir = glm::normalize(r.direction);
        float t = 0.5f * (unitDir.y + 1.0f);
        color = (1.0f - t) * glm::vec3(1.0f) + t * glm::vec3(0.5f, 0.7f, 1.0f);
      }

      data[y * 1920 + x] = RGBA(color);
    }
  }
}


void Renderer::render() {
  update();
  image.update(data);


  ImGui::Begin("Scene");
  auto size = ImGui::GetContentRegionAvail();

  ImGui::Image((ImTextureID)(intptr_t)image.id(), size);
  ImGui::End();
}