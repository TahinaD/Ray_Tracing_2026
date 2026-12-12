#include "ray.h"

Ray::Ray()
{
    origin = glm::vec3(0.0, 0.0, 0.0);
    dirvect = glm::vec3(1.0, 0.0, 0.0);
}

Ray::Ray(const Ray& ray)
{
    origin = ray.origin;
    dirvect = ray.dirvect;
}

Ray::Ray(glm::vec3 rayorigin, const glm::vec3 raydirvect)
{
    origin = rayorigin;
    dirvect = raydirvect;
}

glm::vec3 Ray::getDirVector()
{
    return dirvect;
}

glm::vec3 Ray::pointOnRay(float t)
{
    return origin + t*dirvect;
}
