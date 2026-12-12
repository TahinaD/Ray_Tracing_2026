#include "phongmaterial.h"

PhongMaterial::PhongMaterial()
{
    KAmb = glm::vec3(1.0f, 1.0f, 1.0f);
    KDif = glm::vec3(1.0f, 1.0f, 1.0f);
    KSpec = glm::vec3(1.0f, 1.0f, 1.0f);
    n = 1.0;
}

PhongMaterial::PhongMaterial(const PhongMaterial& phongM)
{
    KAmb = phongM.KAmb;
    KDif = phongM.KDif;
    KSpec = phongM.KSpec;
    n = phongM.n;
}

PhongMaterial::PhongMaterial(glm::vec3 givenKAmb, glm::vec3 givenKDif, glm::vec3 givenKSpec, float givenn)
{
    KAmb = givenKAmb;
    KDif = givenKDif;
    KSpec = givenKSpec;
    n = givenn;
}

glm::vec3 PhongMaterial::getAmbient()
{
    return KAmb;
}

glm::vec3 PhongMaterial::getDiffuse()
{
    return KDif;
}

glm::vec3 PhongMaterial::getSpecular()
{
    return KSpec;
}

float PhongMaterial::getn()
{
    return n;
}
