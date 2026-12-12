#ifndef SPHERE_H
#define SPHERE_H

#include "primitive.h"

class Sphere : public Primitive
{
public:
    Sphere();
    Sphere(const ObjectInstance *obj);
    Sphere(const Sphere& sphere, const ObjectInstance *obj);
    Sphere(glm::vec3 sphereCentre, const ObjectInstance *obj);
    Sphere(glm::vec3 sphereCentre, float sphereRayon, const ObjectInstance *obj);
    Intersection intersect(Ray ray);
    void transform(glm::mat4 matTransform);
    glm::vec3 getNormal(glm::vec3 contact);

private:
    float rayon;
};

#endif // SPHERE_H
