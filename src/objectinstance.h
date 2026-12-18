#pragma once

#include "openglmesh.h"
#include "phongmaterial.h"
#include <memory>
#include <iostream>

class ObjectInstance
{
public:

    enum PrimitiveInfo
    {
        Mesh = 0,
        Sphere = 1,
        Square = 2
    };

    using MeshID = uint32_t;
    using LightID = uint32_t;
    using ObjectInstanceID = uint32_t;

    ObjectInstance(MeshID index, PrimitiveInfo primitiveInfo = Mesh);
    ~ObjectInstance();

    void rebaseTransform(glm::mat4 transform = glm::mat4(1.0f));

    void setScaling(const glm::vec3 &scaling);
    void setTranslation(const glm::vec3 &translation);
    void setRotation(const glm::vec3 &rotation);
    void setPhongMaterial(const glm::vec3 &KAmb, const glm::vec3 &KDif, const glm::vec3 &KSpec, const float &n);
    void setReflexionIndex(const float &reflection);
    void setTransparence(const bool &isTransp);
    void setRefractionIndex(const float &refraction);

    MeshID meshID() const;
    PrimitiveInfo primitiveInfo() const;
    const glm::mat4& modelMatrix() const;

    const glm::vec3 &scaling() const;
    const glm::vec3 &translation() const;
    const glm::vec3 &rotation() const;
    const PhongMaterial &phongMaterial() const;
    const float &reflexionIndex() const;
    const bool &isTransparent() const;
    const float &refractionIndex() const;

    float schlickApprox(float cosIncAngle);

private:

    void updateTransform();

    MeshID m_meshID; //References the ID of a mesh representing the object.
    PrimitiveInfo m_primitiveInfo;
    glm::mat4 m_modelMatrix;
    glm::vec3 m_scaling;
    glm::vec3 m_translation;
    glm::vec3 m_rotation;
    PhongMaterial m_phongMaterial;
    float m_reflexionIndex;
    bool m_isTransparent;
    float m_refractionIndex;
    float m_reflectNormalIndex;
};
