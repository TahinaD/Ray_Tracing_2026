#ifndef RAY_H
#define RAY_H

#include <glm/glm.hpp>

class Ray
{
public:
    Ray();
    Ray(const Ray& ray);
    Ray(glm::vec3 rayorigin, const glm::vec3 raydirvect);

    glm::vec3 getDirVector();
    glm::vec3 pointOnRay(float t);

private:
    glm::vec3 origin;
    glm::vec3 dirvect;
};

#endif // RAY_H
