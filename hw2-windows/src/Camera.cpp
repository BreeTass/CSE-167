#include "Camera.h"

// HW2: You can add more helper functions if you want!


glm::vec3 rotate(const float radians, const glm::vec3 a, const glm::vec3 u) {
    
    // Rodrigues formula: a(a^Tu)+cos(theta)(u-aa^Tu)+sin(theta)(a x u)
    glm::vec3 term1 = a * dot(a, u);
    glm::vec3 term2 = (float) cos(radians) * (u - outerProduct(a, a) * u);
    glm::vec3 term3 = (float) sin(radians) * cross(a, u);

    return term1 + term2 + term3;

}


glm::mat3 rotation(const float degrees,const glm::vec3 axis){
    const float angle = degrees * M_PI / 180.0f; // convert to radians
    
    glm::vec3 e1 = glm::vec3(1.0f, 0.0f, 0.0f);
    glm::vec3 e2 = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 e3 = glm::vec3(0.0f, 0.0f, 1.0f);

    glm::vec3 r1 = rotate(angle, axis, e1);
    glm::vec3 r2 = rotate(angle, axis, e2);
    glm::vec3 r3 = rotate(angle, axis, e3);

    glm::mat3 R = glm::mat3(r1, r2, r3);
    
    return R;
}

void Camera::rotateRight(const float degrees){
    // HW2: Update the class members "eye," "up"

    glm::vec3 z = normalize(eye - target);
    up = normalize(up - dot(z, up) * z);
    glm::vec3 eyeVector = eye - target;
    eyeVector = rotation(degrees, up) * eyeVector;
    eye = target + eyeVector;

}

void Camera::rotateUp(const float degrees){
    // HW2: Update the class members "eye," "up"

    glm::vec3 z = normalize(eye - target);
    up = normalize(up - dot(z, up) * z);
    glm::vec3 x = cross(z, up);
    glm::vec3 eyeVector = eye - target;
    eyeVector = rotation(degrees, x) * eyeVector;
    eye = target + eyeVector;
    up = rotation(degrees, x) * up;
}

void Camera::computeMatrices(){
    // Note that glm matrix column majored.
    // That is, A[i] is the ith column of A,
    // and A_{ij} in math notation is A[j][i] in glm notation.
    
    // HW2: Update the class member "view" for the view matrix using "eye," "target," "up."
    glm::vec3 z = normalize(eye - target);
    up = normalize(up - dot(z, up) * z);
    glm::vec3 x = cross(up, z);

    glm::mat4 C = glm::mat4(1.0f);
    C[0] = glm::vec4(x, 0.0f);
    C[1] = glm::vec4(up, 0.0f);
    C[2] = glm::vec4(z, 0.0f);
    C[3] = glm::vec4(eye, 1.0f);
    
    view = inverse(C);
    
    // HW2: Update the class member "proj" for the perspective matrix using the class members "aspect," "fovy," "nearDist," "farDist."
    float fovy_rad = fovy * M_PI/180.0f; // remember to convert degrees to radians.
    fovy_rad /= 2;
    glm::mat4 temp = glm::mat4(0.0f);
    temp[0][0] = 1 / (aspect * (float) tan(fovy_rad));
    temp[1][1] = 1 / ((float) tan(fovy_rad));
    temp[2][2] = -1 * (farDist + nearDist) / (farDist - nearDist);
    temp[2][3] = -1.0f;
    temp[3][2] = -2 * farDist * nearDist / (farDist - nearDist);

    proj = temp;
    
}

void Camera::reset(){
    eye = eye_default;// position of the eye
    target = target_default;  // look at target
    up = up_default;      // up vector
    fovy = fovy_default;  // field of view in degrees
    aspect = aspect_default; // aspect ratio
    nearDist = near_default; // nearDist clipping distance
    farDist = far_default; // farDist clipping distance
}