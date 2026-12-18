#ifndef SPHERE_H
#define SPHERE_H

#include "primitive.h"

class Sphere : public Primitive
{
public:
    Sphere();
    Sphere(const Sphere& sphere);
    Sphere(glm::vec3 sphereCentre);
    Sphere(glm::vec3 sphereCentre, float sphereRayon);
    Intersection intersect(Ray ray);
    void transform(glm::mat4 matTransform);
    glm::vec3 getNormal(glm::vec3 contact);
    bool isInside(glm::vec3 contact);

private:
    float rayon;
};

#endif // SPHERE_H
