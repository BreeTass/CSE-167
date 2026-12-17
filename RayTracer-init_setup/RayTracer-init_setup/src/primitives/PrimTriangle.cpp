#define GLM_FORCE_RADIANS
#define GLM_ENABLE_EXPERIMENTAL
#include "PrimTriangle.h"

#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>
#include <iostream>

#include "Intersection.h"
#include "Ray.h"

PrimTriangle::PrimTriangle(std::vector<glm::vec3>& vertices, std::vector<glm::vec3>& normals) {
    this->vertices[0] = vertices[0];
    this->vertices[1] = vertices[1];
    this->vertices[2] = vertices[2];

    this->normals[0] = normals[0];
    this->normals[1] = normals[1];
    this->normals[2] = normals[2];
}

bool PrimTriangle::intersect(const Ray& ray, Intersection& out_hit) const {
    using namespace glm;
    /**
     * NOTE: Ray is already transformed to the Model coordinate space.
     */
    constexpr float kEpsilon = 1e-6f;

    /**
     * TODO(Task 2.2):
     * Implement nearest valid ray-triangle intersection (Moller-Trumbore).
     *
     * Suggested steps:
     * 1) Compute triangle edges.
     * 2) Compute determinant and reject near-parallel rays.
     * 3) Solve barycentric coordinates u, v (inside-triangle checks).
     * 4) Solve t and keep only front-facing hits (t > kEpsilon).
     * 5) Interpolate smooth normal and write `out_hit`.
     *
     * Once valid:
     * out_hit = {t, point, normal, const_cast<PrimTriangle *>(this), nullptr};
     */

    vec3 edge1 = vertices[1] - vertices[0];
    vec3 edge2 = vertices[2] - vertices[0];

    vec3 ray_cross_e2 = cross(ray.dir, edge2);
    float determinant = dot(edge1, ray_cross_e2);

    if (abs(determinant) < kEpsilon) {
        return false;
    }

    vec3 s = ray.p0 - vertices[0];
    float u = dot(s, ray_cross_e2) / determinant;
    if (u < -kEpsilon || u > 1 + kEpsilon) {
        return false;
    }

    vec3 s_cross_e1 = cross(s, edge1);
    float v = dot(ray.dir, s_cross_e1) / determinant;
    if (v < -kEpsilon || u + v > 1 + kEpsilon) {
        return false;
    }

    float t = dot(edge2, s_cross_e1) / determinant;

    if (t < kEpsilon) {
        return false;
    }

    vec3 Phit = ray.p0 + t * ray.dir;
    vec3 Nhit = normalize(cross(edge1, edge2));

    //out_hit = { t, point, normal, const_cast<PrimTriangle*>(this), nullptr };
      
    out_hit = { t, Phit, Nhit, const_cast<PrimTriangle*>(this), nullptr };

    return true;  // Return `true` if intersection happened, otherwise return `false`.
}