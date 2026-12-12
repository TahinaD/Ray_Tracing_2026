#ifndef INTERSECTION_H
#define INTERSECTION_H

#include <glm/glm.hpp>

class Intersection
{
public:
    Intersection();
    Intersection(const Intersection& intersect);
    Intersection(bool interExist, float interDistOrigin, glm::vec3 normal);

    bool intersectionExists();
    float distanceOriginToIntersection();
    glm::vec3 normalIntersect();

private:
    bool existIntersection;
    float distOriginIntersect;
    glm::vec3 normalSurface;
};

#endif // INTERSECTION_H
