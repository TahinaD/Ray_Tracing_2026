#pragma once

#include "imagergb.h"
#include "scene.h"
#include "objectinstance.h"
#include "sphere.h"
#include "square.h"
#include <algorithm>
#include <glm/gtx/string_cast.hpp>

class RayTracingRenderer
{
public:
    RayTracingRenderer();
    bool lightObstruction(Ray fromObject);
    
    glm::vec3 renderPixel(Ray raycam, int rebondsMax, float nOut, int fieldIndex);
    
    glm::vec3 computePhong(const ObjectInstance &obj, glm::vec3 N, glm::vec3 V, glm::vec3 point, DirectionalPhongLight sceneLight);
    glm::vec3 renderPixel(Ray raycam, int rebondsMax, std::vector<DirectionalPhongLight> sceneLights);
    
    ImageRGB renderScene(const Scene scene);

private:
    std::vector<ObjectInstance> objects;
    
    std::vector<Sphere> spheres;
    std::vector<Square> squares;
    std::vector<Mesh> meshes;
    
    std::vector<int> spheresOBI;
    std::vector<int> squaresOBI;
    std::vector<int> meshesOBI;

    unsigned int nObj;
};
