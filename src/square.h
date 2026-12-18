#ifndef SQUARE_H
#define SQUARE_H

#include "primitive.h"

class Square : public Primitive
{
public:
    Square();
    Square(const Square& square);
    Square(glm::vec3 squareCentre);
    Square(glm::vec3 squareCentre, glm::vec3 squareVheight, glm::vec3 squareVwidth);

    bool isInSquare(glm::vec3 point);
    Intersection intersect(Ray ray);
    void transform(glm::mat4 matTransform);
    glm::vec3 getNormal(glm::vec3 contact);
    bool isBehindPlane(glm::vec3 contact);

private:
    glm::vec3 vheight;
    glm::vec3 vwidth;
    glm::vec3 vnormal;
};

#endif // SQUARE_H
