#include "sphere.h"

Sphere::Sphere()
{
    centre = glm::vec3(0.0, 0.0, 0.0);
    rayon = 1.0;
}

Sphere::Sphere(const ObjectInstance *obj) : Primitive(obj)
{
    centre = glm::vec3(0.0, 0.0, 0.0);
    rayon = 1.0;
}

Sphere::Sphere(const Sphere& sphere, const ObjectInstance *obj) : Primitive(obj)
{
    centre = sphere.centre;
    rayon = sphere.rayon;
}

Sphere::Sphere(glm::vec3 sphereCentre, const ObjectInstance *obj) : Primitive(obj)
{
    centre = sphereCentre;
    rayon = 1.0;
}

Sphere::Sphere(glm::vec3 sphereCentre, float sphereRayon, const ObjectInstance *obj) : Primitive(obj)
{
    centre = sphereCentre;
    rayon = sphereRayon;
}

Intersection Sphere::intersect(Ray ray)
{
    glm::vec3 d = ray.getDirVector();
    glm::vec3 OC = ray.pointOnRay(0) - centre;
    float a = glm::dot(d, d);
    float b = 2*glm::dot(d, OC);
    float c = glm::length(OC)*glm::length(OC) - rayon*rayon;
    float discr = b*b - 4*a*c;
    float t = -b/(2*a);
    if (discr == 0 && t >= 0)
        return Intersection(true, t, getNormal(ray.pointOnRay(t)));
    else {
        float t1 = (-b-std::sqrt(discr))/(2.0*a);
        float t2 = (-b+std::sqrt(discr))/(2.0*a);
        if (t1 >= 0 || t2 >= 0)
        {
            float t = (t1 >= 0 ? (t1 < t2 ? t1 : t2) : t2);
            return Intersection(true, t, getNormal(ray.pointOnRay(t)));
        }
    }
    return Intersection();
}

void Sphere::transform(glm::mat4 matTransform)
{
    centre = glm::vec3(matTransform * glm::vec4(centre, 1.0f));
    rayon = glm::length(glm::vec3(matTransform * glm::vec4(rayon, 0.0f, 0.0f, 0.0f)));
    //std::cout << centre[0] << "," << centre[1] << "," << centre[2] << " " << rayon << std::endl;
}

glm::vec3 Sphere::getNormal(glm::vec3 contact)
{
    return contact - centre;
}
