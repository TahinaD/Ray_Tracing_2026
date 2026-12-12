#include "square.h"

Square::Square()
{
    centre = glm::vec3(0.0f, 0.0f, 0.0f);
    vheight = glm::vec3(0.0f, 1.0f, 0.0f);
    vwidth = glm::vec3(1.0f, 0.0f, 0.0f);
    vnormal = glm::cross(vheight, vwidth);
}

Square::Square(const ObjectInstance *obj) : Primitive(obj)
{
    centre = glm::vec3(0.0f, 0.0f, 0.0f);
    vheight = glm::vec3(0.0f, 1.0f, 0.0f);
    vwidth = glm::vec3(1.0f, 0.0f, 0.0f);
    vnormal = glm::cross(vheight, vwidth);
}

Square::Square(const Square& square, const ObjectInstance *obj) : Primitive(obj)
{
    centre = square.centre;
    vheight = square.vheight;
    vwidth = square.vwidth;
    vnormal = square.vnormal;
}

Square::Square(glm::vec3 squareCentre, const ObjectInstance *obj) : Primitive(obj)
{
    centre = squareCentre;
    vheight = glm::vec3(0.0f, 1.0f, 0.0f);
    vwidth = glm::vec3(1.0f, 0.0f, 0.0f);
    vnormal = glm::cross(vheight, vwidth);
}

Square::Square(glm::vec3 squareCentre, glm::vec3 squareVheight, glm::vec3 squareVwidth, const ObjectInstance *obj) : Primitive(obj)
{
    centre = squareCentre;
    vheight = squareVheight;
    vwidth = squareVwidth;
    vnormal = glm::normalize(glm::cross(vheight, vwidth));
}

bool Square::isInSquare(glm::vec3 point)
{
    glm::vec3 CP = point - (centre - 0.5f*(vwidth + vheight));
    float compareWidth = glm::dot(CP, vwidth), compareHeight = glm::dot(CP, vheight), lengthWidth = glm::length(vwidth), lengthHeight = glm::length(vheight);
    return compareWidth >= 0 && compareWidth <= lengthWidth*lengthWidth && compareHeight >= 0 && compareHeight <= lengthHeight*lengthHeight;
}

Intersection Square::intersect(Ray ray)
{
    float directnorm = glm::dot(vnormal, ray.getDirVector());
    if (directnorm > 0.005f)
    {
        float t = (glm::dot(centre, vnormal) - glm::dot(ray.pointOnRay(0), vnormal))/directnorm;
        glm::vec3 contact = ray.pointOnRay(t);
        if (t > 0 && isInSquare(contact))
            return Intersection(true, t, getNormal(contact));
    }
    return Intersection();
}

void Square::transform(glm::mat4 matTransform)
{
    centre = glm::vec3(matTransform * glm::vec4(centre, 1.0f));
    vheight = glm::vec3(matTransform * glm::vec4(vheight, 0.0f));
    vwidth = glm::vec3(matTransform * glm::vec4(vwidth, 0.0f));
    vnormal = glm::normalize(glm::cross(vheight, vwidth));
}

glm::vec3 Square::getNormal(glm::vec3 contact)
{
    return vnormal;
}
