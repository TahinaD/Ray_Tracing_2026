#include "primitive.h"

Primitive::Primitive()
{

}

Intersection Primitive::intersect(Ray ray)
{
    return Intersection();
}

void Primitive::transform(glm::mat4 matTransform)
{
    centre = glm::vec3(matTransform * glm::vec4(centre, 1.0f));
}

glm::vec3 Primitive::getCentre()
{
    return centre;
}

glm::vec3 Primitive::getNormal(glm::vec3 contact)
{
    return contact;
}
