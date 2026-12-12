#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <glm/glm.hpp>

class PhongMaterial {
public:
    PhongMaterial();
    PhongMaterial(const PhongMaterial& phongM);
    PhongMaterial(glm::vec3 givenKAmb, glm::vec3 givenKDif, glm::vec3 givenKSpec, float givenn);
    glm::vec3 getAmbient();
    glm::vec3 getDiffuse();
    glm::vec3 getSpecular();
    float getn();

private:
    glm::vec3 KAmb;
    glm::vec3 KDif;
    glm::vec3 KSpec;
    float n;
};

#endif // PRIMITIVE_H
