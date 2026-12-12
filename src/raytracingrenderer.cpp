#include "raytracingrenderer.h"


RayTracingRenderer::RayTracingRenderer()
{

}

glm::vec3 RayTracingRenderer::renderPixel(Ray raycam, int rebondsMax)
{
    if (rebondsMax < 0)
        return glm::vec3(0.0f, 0.0f, 0.0f);

    Intersection intersectObj;
    glm::vec3 dirReflect, rayDir = raycam.getDirVector();
    //glm::vec3 color;
    float reflectIndex;

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            reflectIndex = spheres[isp].getOI().reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3(0.0f, 0.0f, (float)(isp+1)/(float)spheres.size());
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            return renderPixel(Ray(raycam.pointOnRay(intersectObj.distanceOriginToIntersection() - 0.005f), dirReflect), rebondsMax-1);
            /*if (color == glm::vec3(0.0f, 0.0f, 0.0f))
                color = glm::vec3(0.0f, 0.0f, (float)(isp+1)/(float)spheres.size());
            else
                color += glm::vec3(0.0f, 0.0f, (float)(isp+1)*reflectIndex/(float)spheres.size());
            return color;*/
        }
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            reflectIndex = squares[isq].getOI().reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3(0.0f, (float)(isq+1)/(float)squares.size(), 0.0f);
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            return renderPixel(Ray(raycam.pointOnRay(intersectObj.distanceOriginToIntersection() - 0.005f), dirReflect), rebondsMax-1);
            //std::cout << "Touché : " << color[0] << "," << color[1] << "," << color[2] << ", distance : " << intersectObj.distanceOriginToIntersection() << std::endl;
            /*if (color == glm::vec3(0.0f, 0.0f, 0.0f))
                color = glm::vec3(0.0f, (float)(isq+1)/(float)squares.size(), 0.0f);
            else
                color += glm::vec3(0.0f, (float)(isq+1)*reflectIndex/(float)squares.size(), 0.0f);
            return color;*/
        }
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            reflectIndex = meshesOBI[im].reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3((float)(im+1)/(float)meshes.size(), 0.0f, 0.0f);
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            return renderPixel(Ray(raycam.pointOnRay(intersectObj.distanceOriginToIntersection() - 0.005f), dirReflect), rebondsMax-1);
            //std::cout << "Touché : " << color[0] << "," << color[1] << "," << color[2] << ", distance : " << intersectObj.distanceOriginToIntersection() << std::endl;
            /*if (color == glm::vec3(0.0f, 0.0f, 0.0f))
                color = glm::vec3(0.0f, (float)(isq+1)/(float)squares.size(), 0.0f);
            else
                color += glm::vec3(0.0f, (float)(isq+1)*reflectIndex/(float)squares.size(), 0.0f);
            return color;*/
        }
    }

    return glm::vec3(0.0f, 0.0f, 0.0f);
}

glm::vec3 computePhong(const ObjectInstance &obj, glm::vec3 N, glm::vec3 V, DirectionalPhongLight sceneLight)
{
    PhongMaterial material = obj.phongMaterial();
    glm::mat4 matModel = obj.modelMatrix();
    glm::vec3 transformed_normal = glm::normalize(glm::vec3(glm::transpose(glm::inverse(matModel)) * glm::vec4(N, 0.0f)));
    glm::vec3 Ia = sceneLight.ambient * material.getAmbient();
    
    glm::vec3 L = glm::normalize(-sceneLight.orientation);
    float dot_prod = std::max(glm::dot(L, transformed_normal), 0.0f);
    glm::vec3 Id = sceneLight.diffuse * material.getDiffuse() * dot_prod;
    
    glm::vec3 R = glm::reflect(-L, transformed_normal);
    dot_prod = std::max(glm::dot(R, glm::normalize(V)), 0.0f);
    glm::vec3 Is = sceneLight.specular * material.getSpecular() * std::pow(dot_prod, material.getn());
    
    return Ia + Id + Is;
}

glm::vec3 RayTracingRenderer::renderPixel(Ray raycam, int rebondsMax, std::vector<DirectionalPhongLight> sceneLights)
{
    if (rebondsMax < 0)
        return glm::vec3(0.0f, 0.0f, 0.0f);
    
    Intersection intersectObj;
    float distance = 1000.0f;
    glm::vec3 normal;
    bool hit = false;
    int iCloseObj;
    ObjectInstance::PrimitiveInfo type = ObjectInstance::Sphere;
    glm::vec3 dirReflect, rayDir = raycam.getDirVector();

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            iCloseObj = isp;
        }
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            type = ObjectInstance::Square;
            iCloseObj = isq;
        }
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            type = ObjectInstance::Mesh;
            iCloseObj = im;
        }
    }

    if (hit) {
        float reflectIndex;
        if (type == ObjectInstance::Sphere) {
            reflectIndex = spheres[iCloseObj].getOI().reflexionIndex();
            if (reflectIndex != 0.0f) {
                dirReflect = glm::reflect(rayDir, normal);
                return reflectIndex * renderPixel(Ray(raycam.pointOnRay(distance - 0.005f), dirReflect), rebondsMax-1, sceneLights);
            }
            return computePhong(spheres[iCloseObj].getOI(), normal, rayDir, sceneLights[0]);
        } else if (type == ObjectInstance::Square) {
            reflectIndex = squares[iCloseObj].getOI().reflexionIndex();
            if (reflectIndex != 0.0f) {
                dirReflect = glm::reflect(rayDir, normal);
                return reflectIndex * renderPixel(Ray(raycam.pointOnRay(distance - 0.005f), dirReflect), rebondsMax-1, sceneLights);
            }
            return computePhong(squares[iCloseObj].getOI(), normal, rayDir, sceneLights[0]);
        } else {
            reflectIndex = meshesOBI[iCloseObj].reflexionIndex();
            if (reflectIndex != 0.0f) {
                dirReflect = glm::reflect(rayDir, normal);
                return reflectIndex * renderPixel(Ray(raycam.pointOnRay(distance - 0.005f), dirReflect), rebondsMax-1, sceneLights);
            }
            return computePhong(meshesOBI[iCloseObj], normal, rayDir, sceneLights[0]);
        }
    }
    return glm::vec3(0.0f, 0.0f, 0.0f);
}

ImageRGB RayTracingRenderer::renderScene(const Scene scene)
{
    spheres.clear();
    squares.clear();
    meshes.clear();
    meshesOBI.clear();
    unsigned int width = 1600, height = 900;
    ImageRGB renderedscene = ImageRGB(width, height);
    TrackballCamera cam = scene.camera();
    glm::mat4 matView = cam.view();
    glm::vec3 pixelcam, modelreturn, camOrigin = cam.position();

    std::vector<ObjectInstance> objects = scene.objectInstances();
    for (const ObjectInstance &obj : objects) {
        if (obj.primitiveInfo() == ObjectInstance::Sphere) {
            Sphere sp = Sphere(&obj);
            sp.transform(obj.modelMatrix());
            spheres.push_back(sp);
        }
        else if (obj.primitiveInfo() == ObjectInstance::Square) {
            Square sq = Square(&obj);
            sq.transform(obj.modelMatrix());
            squares.push_back(sq);
        } else {
            meshes.push_back(scene.mesh(obj.meshID()));
            meshesOBI.push_back(obj);
        }
    }

    std::cout << "\nChargement rendu...\n" << std::endl;
    for (unsigned int y = 0; y < height; y++)
    {
        for (unsigned int x = 0; x < width; x++)
        {
            modelreturn = glm::vec3(0.0f, 0.0f, 0.0f);
            pixelcam = glm::vec3(glm::inverse(matView) * glm::vec4(cam.cameraPlanPoint((float)x/(float)width, (float)y/(float)height), 1.0f));
            Ray raycam(camOrigin, glm::normalize(pixelcam - camOrigin));
            //std::cout << "Pixel " << x << "," << y << std::endl;
            renderedscene.pixel(x, y) = renderPixel(raycam, 2, scene.lights());
            //std::cout << renderedscene.pixel(x, y)[0] << "," << renderedscene.pixel(x, y)[1] << "," << renderedscene.pixel(x, y)[2] << " ";
            if (y%100 == 0 && x%100 == 0)
                std::cout << "#";
        }
        //std::cout << " " << std::endl;
        if (y%100 == 0)
            std::cout << std::endl;
    }
    std::cout << "\nRendu complet." << std::endl;
    return renderedscene;
}
