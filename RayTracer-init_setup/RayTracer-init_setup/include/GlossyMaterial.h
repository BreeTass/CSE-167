#ifndef __GLOSSY_MATERIAL_H__
#define __GLOSSY_MATERIAL_H__

#include <glm/glm.hpp>

#include "MaterialBase.h"

class GlossyMaterial : public MaterialBase {
   public:
    glm::vec3 albedo;
    float kd;
    float ks;
    int shininess;

    explicit GlossyMaterial(glm::vec3 albedo, float kd, float ks, int shininess)
        : albedo(SRGBToLinear(glm::clamp(albedo, glm::vec3(0.0f), glm::vec3(1.0f)))),
        kd(kd),
        ks(ks),
        shininess(shininess) {}

    Ray sample_ray_and_update_radiance(Ray &ray, Intersection &intersection) override;
    glm::vec3 color_of_last_bounce(Ray &ray, Intersection &intersection, Scene const &scene) override;

   private:
    glm::vec3 get_direct_lighting(Ray& ray, Intersection const &intersection, Scene const &scene) const;
};

#endif
