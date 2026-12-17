#include "PrimSphere.h"

#include <iostream>
#include <utility>

#include "Intersection.h"
#include "Ray.h"

bool PrimSphere::intersect(const Ray& ray, Intersection& out_hit) const {
    /**
     * NOTE: Ray is already transformed to the Model coordinate space.
     */
    using namespace glm;
    constexpr float kEpsilon = 1e-6f;

    /**
     * TODO(Task 2.1):
     * Implement ray-sphere intersection and write the nearest valid hit to `out_hit`.
     *
     * Suggested steps:
     * 1) Build quadratic coefficients for sphere equation.
     * 2) Compute discriminant and reject invalid cases.
     * 3) Pick nearest positive t (front-facing hit only).
     * 4) Compute hit point and unit normal.
     *
     * Once you compute a valid intersection, populate `out_hit` as:
     * out_hit = {t, point, normal, const_cast<PrimSphere *>(this), nullptr};
     *
     * Note:
     * - Model pointer should remain nullptr here; ModelBase assigns it later.
     * - Only accept intersections with t > kEpsilon.
     */

    vec3 O = ray.p0 - center;
    vec3 D = ray.dir;
    float R = radius;

    float a = dot(D, D);
    float b = 2 * dot(O, D);
    float c = dot(O, O) - (R * R);

    float discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return false;
    }

    float pt1 = (-b + sqrt(discriminant)) / (2 * a);
    float pt2 = (-b - sqrt(discriminant)) / (2 * a);

    float t;
    if (pt1 && pt2 >= kEpsilon) {
        t = min(pt1, pt2);
    }
    else if (pt1 >= kEpsilon) {
        t = pt1;
    }
    else if (pt2 >= kEpsilon) {
        t = pt2;
    }
    else {
        return false;
    }

    vec3 Phit = ray.p0 + ray.dir * t;
    vec3 Nhit = normalize(Phit - center);

    // out_hit = {t, point, normal, const_cast<PrimSphere *>(this), nullptr};
    out_hit = { t, Phit, Nhit, const_cast<PrimSphere*>(this), nullptr };

    return true;  // Return `true` if intersection happened, otherwise return `false`.
}