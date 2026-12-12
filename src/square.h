#ifndef SQUARE_H
#define SQUARE_H

#include "primitive.h"

class Square : public Primitive
{
public:
    Square();
    Square(const ObjectInstance *obj);
    Square(const Square& square, const ObjectInstance *obj);
    Square(glm::vec3 squareCentre, const ObjectInstance *obj);
    Square(glm::vec3 squareCentre, glm::vec3 squareVheight, glm::vec3 squareVwidth, const ObjectInstance *obj);

    bool isInSquare(glm::vec3 point);
    Intersection intersect(Ray ray);
    void transform(glm::mat4 matTransform);
    glm::vec3 getNormal(glm::vec3 contact);

private:
    glm::vec3 vheight;
    glm::vec3 vwidth;
    glm::vec3 vnormal;
};

#endif // SQUARE_H
