#pragma once
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <gl/GL.h>

#include "image.hpp"
#include <cmath>

#include "Entities/ray.hpp"
#include "Entities/camera.hpp"


class Renderer {
public:
  explicit Renderer(Camera const &c) : c(c) { data = new int[1920 * 1080]; }
  Camera const&c;

  Image image{{1920, 1080}};
  int *data;

  void render();
  void update();

  bool intersectSphere(Ray const& ray, Sphere const& sphere, float& tHit, glm::vec3& normal) {
    glm::vec3 oc = ray.origin - sphere.center;
    float a = glm::dot(ray.direction, ray.direction);
    float b = 2.0f * glm::dot(oc, ray.direction);
    float c = glm::dot(oc, oc) - sphere.radius * sphere.radius;
    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0)
      return false;

    float sqrtD = sqrt(discriminant);
    float t0 = (-b - sqrtD) / (2.0f * a);
    float t1 = (-b + sqrtD) / (2.0f * a);

    // choose nearest positive t
    float t = (t0 > 0) ? t0 : t1;
    if (t < 0)
      return false;

    tHit = t;
    glm::vec3 hitPoint = ray.origin + t * ray.direction;
    normal = glm::normalize(hitPoint - sphere.center);
    return true;
  }

  glm::vec3 shadeNormal(const glm::vec3 &normal) {
    return 0.5f * (normal + glm::vec3(1.0f)); // map [-1,1] → [0,1]
  }

  uint32_t RGBA(glm::vec3 const &col) {
    uint8_t r = (uint8_t)(glm::clamp(col.r, 0.0f, 1.0f) * 255.0f);
    uint8_t g = (uint8_t)(glm::clamp(col.g, 0.0f, 1.0f) * 255.0f);
    uint8_t b = (uint8_t)(glm::clamp(col.b, 0.0f, 1.0f) * 255.0f);
    return (r << 0) | (g << 8) | (b << 16) | (255 << 24);
  }
};
