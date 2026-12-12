#include "intersection.h"

Intersection::Intersection()
{
    existIntersection = false;
    distOriginIntersect = 0.0f;
    normalSurface = glm::vec3(0.0f, 0.0f, 0.0f);
}

Intersection::Intersection(const Intersection& intersect)
{
    existIntersection = intersect.existIntersection;
    distOriginIntersect = intersect.distOriginIntersect;
    normalSurface = intersect.normalSurface;
}

Intersection::Intersection(bool interExist, float interDistOrigin, glm::vec3 normal)
{
    existIntersection = interExist;
    distOriginIntersect = interDistOrigin;
    normalSurface = normal;
}

bool Intersection::intersectionExists()
{
    return existIntersection;
}

float Intersection::distanceOriginToIntersection()
{
    return distOriginIntersect;
}

glm::vec3 Intersection::normalIntersect()
{
    return normalSurface;
}
