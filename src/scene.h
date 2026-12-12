#pragma once

#include "objectinstance.h"
#include "trackballcamera.h"
#include "light.h"

class Scene
{
public:
    Scene();

    using MeshID = uint32_t;
    using LightID = uint32_t;
    using ObjectInstanceID = uint32_t;

    MeshID addMesh(const Mesh &mesh);
    LightID addLight(const DirectionalPhongLight &light);
    ObjectInstanceID uploadObjectInstance(const ObjectInstance &objectInstance);

    TrackballCamera &camera() { return m_camera; }
    const TrackballCamera &camera() const { return m_camera; }

    const std::vector<Mesh> &meshes() const { return m_meshes; }
    const std::vector<DirectionalPhongLight> &lights() const { return m_phongLights; }
    const std::vector<ObjectInstance> &objectInstances() const { return m_objectInstances; }

    Mesh &mesh(MeshID meshID) { return m_meshes[meshID]; }
    const Mesh &mesh(MeshID meshID) const { return m_meshes[meshID]; }

    DirectionalPhongLight &light(LightID lightID) { return m_phongLights[lightID]; }
    const DirectionalPhongLight &light(LightID lightID) const { return m_phongLights[lightID]; }

    ObjectInstance &objectInstance(ObjectInstanceID objectInstanceID) { return m_objectInstances[objectInstanceID]; }
    const ObjectInstance &objectInstance(ObjectInstanceID objectInstanceID) const { return m_objectInstances[objectInstanceID]; }

private:

    //TODO: add whatever you need in the scene (lights for instance).

    TrackballCamera m_camera;
    std::vector<Mesh> m_meshes;
    std::vector<DirectionalPhongLight> m_phongLights;
    std::vector<ObjectInstance> m_objectInstances;
};
