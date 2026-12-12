#pragma once

#include "ray.h"
#include "intersection.h"
#include "objectinstance.h"
#include <iostream>

class Primitive
{
public:
    Primitive();

    virtual Intersection intersect(Ray ray);
    virtual void transform(glm::mat4 matTransform);
    virtual glm::vec3 getCentre();
    virtual glm::vec3 getNormal(glm::vec3 contact);

protected:
    glm::vec3 centre;
};
