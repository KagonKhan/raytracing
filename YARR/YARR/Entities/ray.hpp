#ifndef YARR_ENTITY_RAY_HPP
#define YARR_ENTITY_RAY_HPP

#include <glm/glm.hpp>

struct Ray {
  glm::vec3 origin;
  glm::vec3 direction;
};

struct HitRecord {
  float t;
  glm::vec3 point;
  glm::vec3 normal;
};

struct Sphere {
  glm::vec3 center;
  float radius;
};

#endif // YARR_ENTITY_RAY_HPP