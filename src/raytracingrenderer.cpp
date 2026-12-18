#include "raytracingrenderer.h"


RayTracingRenderer::RayTracingRenderer()
{

}

bool changeClosest(int & iToChange, int iNew, float & distanceToChange, float distanceNew, glm::vec3 & normToChange, glm::vec3 normNew)
{
    iToChange = iNew;
    distanceToChange = distanceNew;
    normToChange = normNew;
    return true;
}

bool RayTracingRenderer::lightObstruction(Ray fromObject)
{
    Intersection intersectObj;
    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(fromObject);
        if (intersectObj.intersectionExists()) return true;
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(fromObject);
        if (intersectObj.intersectionExists()) return true;
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(fromObject);
        if (intersectObj.intersectionExists()) return true;
    }

    return false;
}

glm::vec3 computeRefract(glm::vec3 incidentRay, glm::vec3 normal, float nInc, float nRefract, bool & refractPossible)
{
    float ratioN = nInc/nRefract;
    float cosInc = glm::dot(-incidentRay, normal)/(glm::length(incidentRay) + glm::length(normal));
    float sin_square_refract = (ratioN*ratioN)*(1 - cosInc*cosInc);
    refractPossible = (sin_square_refract <= 1);
    if (!refractPossible)
        return glm::vec3(0.0f, 0.0f, 0.0f);
    return ratioN * incidentRay + (ratioN * cosInc - glm::sqrt(1 - sin_square_refract)) * normal;
}

glm::vec3 RayTracingRenderer::renderPixel(Ray raycam, int rebondsMax, float nOut, int fieldIndex)
{
    if (rebondsMax < 0)
        return glm::vec3(0.0f, 0.0f, 0.0f);

    Intersection intersectObj;
    glm::vec3 dirReflect, contact, contribReflect, refractRay, contribRefract, result;
    glm::vec3 rayDir = raycam.getDirVector(), normal = glm::vec3(0.0f, 0.0f, 0.0f);
    //glm::vec3 color;
    float reflectIndex, refractIndex, nInc, nRefr, reflectSchlick = 0.0f, distance = 1000.0f;
    bool refractExist = false, hit = false;
    int iCloseObj = -1;

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, spheresOBI[isp], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, squaresOBI[isq], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, meshesOBI[im], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    if (hit) {
        reflectIndex = objects[iCloseObj].reflexionIndex();
        if (reflectIndex == 0.0f) return glm::vec3(0.0f, (float)(iCloseObj+1)/(float)nObj, (float)(iCloseObj+1)/(float)nObj);

        contact = raycam.pointOnRay(distance);
        dirReflect = glm::reflect(rayDir, normal);
        contribReflect = renderPixel(Ray(contact - 0.005f*rayDir, dirReflect), rebondsMax-1, nOut, fieldIndex);
        if (objects[iCloseObj].isTransparent()) {
            refractIndex = objects[iCloseObj].refractionIndex();
            nInc = ((fieldIndex == iCloseObj) ? refractIndex : nOut);
            nRefr = (nInc == nOut ? refractIndex : nOut);
            //std::cout << "Sortie de la sphere ? " << (type == ObjectInstance::Sphere && fieldIndex == (int)isp) << std::endl;
            //std::cout << "nInc : " << nInc << ", nRefr : " << nRefr << ", nRebonds : " << rebondsMax << std::endl;
            
            reflectSchlick = objects[iCloseObj].schlickApprox(glm::dot(normal, -rayDir)/(glm::length(normal) + glm::length(rayDir)));
            refractRay = computeRefract(rayDir, normal, nInc, nRefr, refractExist);
            contribRefract = (!refractExist ? refractRay : renderPixel(Ray(contact + 0.005f*rayDir, refractRay), rebondsMax-1, nRefr, iCloseObj));
            result = reflectSchlick*contribReflect + (1 - reflectSchlick)*contribRefract;
            return (glm::vec3(std::min(1.0f, result[0]), std::min(1.0f, result[1]), std::min(1.0f, result[2])));
        }
        return reflectIndex * contribReflect;
    }
    return glm::vec3(0.0f, 0.0f, 0.0f);

    /*for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            //std::cout << "Sphere touchée : " << isp << std::endl;
            contact = raycam.pointOnRay(intersectObj.distanceOriginToIntersection());
            //std::cout << "Contact : " << to_string(contact) << std::endl;
            reflectIndex = objects[spheresOBI[isp]].reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3(0.0f, 0.0f, (float)(isp+1)/(float)spheres.size());
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            contribReflect = renderPixel(Ray(contact - 0.005f*rayDir, dirReflect), rebondsMax-1, nOut, type, fieldIndex);
            if (objects[spheresOBI[isp]].isTransparent()) {
                refractIndex = objects[spheresOBI[isp]].refractionIndex();
                nInc = ((type == ObjectInstance::Sphere && fieldIndex == (int)isp) ? refractIndex : nOut);
                nRefr = (nInc == nOut ? refractIndex : nOut);
                //std::cout << "Sortie de la sphere ? " << (type == ObjectInstance::Sphere && fieldIndex == (int)isp) << std::endl;
                //std::cout << "nInc : " << nInc << ", nRefr : " << nRefr << ", nRebonds : " << rebondsMax << std::endl;
                
                glm::vec3 normal = spheres[isp].getNormal(contact);
                reflectSchlick = objects[spheresOBI[isp]].schlickApprox(glm::dot(normal, -rayDir)/(glm::length(normal) + glm::length(rayDir)));
                glm::vec3 refractRay = computeRefract(rayDir, normal, nInc, nRefr, refractExist);
                glm::vec3 contribRefract = (!refractExist ? refractRay : renderPixel(Ray(contact + 0.005f*rayDir, refractRay), rebondsMax-1, nRefr, ObjectInstance::Sphere, isp));
                result = reflectSchlick*contribReflect + (1 - reflectSchlick)*contribRefract;
                return (glm::vec3(std::min(1.0f, result[0]), std::min(1.0f, result[1]), std::min(1.0f, result[2])));
            }
            return reflectIndex * contribReflect;
            if (color == glm::vec3(0.0f, 0.0f, 0.0f))
                color = glm::vec3(0.0f, 0.0f, (float)(isp+1)/(float)spheres.size());
            else
                color += glm::vec3(0.0f, 0.0f, (float)(isp+1)*reflectIndex/(float)spheres.size());
            return color;
        }
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            contact = raycam.pointOnRay(intersectObj.distanceOriginToIntersection());
            reflectIndex = objects[squaresOBI[isq]].reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3(0.0f, (float)(isq+1)/(float)squares.size(), 0.0f);
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            return reflectIndex * renderPixel(Ray(contact - 0.005f*rayDir, dirReflect), rebondsMax-1, nOut, type, fieldIndex);
        }
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists()) {
            reflectIndex = objects[meshesOBI[im]].reflexionIndex();
            if (reflectIndex == 0.0f) return glm::vec3((float)(im+1)/(float)meshes.size(), 0.0f, 0.0f);
            
            dirReflect = glm::reflect(rayDir, intersectObj.normalIntersect());
            return reflectIndex * renderPixel(Ray(contact - 0.005f*rayDir, dirReflect), rebondsMax-1, nOut, type, fieldIndex);
        }
    }

    return glm::vec3(0.0f, 0.0f, 0.0f);*/
}

glm::vec3 RayTracingRenderer::computePhong(const ObjectInstance &obj, glm::vec3 N, glm::vec3 V, glm::vec3 point, DirectionalPhongLight sceneLight)
{
    PhongMaterial material = obj.phongMaterial();
    glm::vec3 Ia = sceneLight.ambient * material.getAmbient();

    if (lightObstruction(Ray(point, -sceneLight.orientation)))
        return Ia;
    
    glm::vec3 L = glm::normalize(-sceneLight.orientation);
    float dot_prod = std::max(glm::dot(L, N), 0.0f);
    glm::vec3 Id = sceneLight.diffuse * material.getDiffuse() * dot_prod;
    
    glm::vec3 R = glm::reflect(-L, N);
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
    glm::vec3 normal = glm::vec3(0.0f, 0.0f, 0.0f);
    bool hit = false;
    int iCloseObj = -1;

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, spheresOBI[isp], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, squaresOBI[isq], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, meshesOBI[im], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    if (hit) {
        glm::vec3 rayDir = raycam.getDirVector();
        float reflectIndex = objects[iCloseObj].reflexionIndex();
        if (reflectIndex != 0.0f) {
            glm::vec3 dirReflect = glm::reflect(rayDir, normal);
            return reflectIndex * renderPixel(Ray(raycam.pointOnRay(distance - 0.005f), dirReflect), rebondsMax-1, sceneLights);
        }
        return computePhong(objects[iCloseObj], normal, -rayDir, raycam.pointOnRay(distance - 0.005f), sceneLights[0]);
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
    glm::vec3 pixelcam, modelreturn, camOrigin = cam.position(), camTarget = cam.getTarget();

    objects = scene.objectInstances();
    nObj = objects.size();
    for (long unsigned int iobj = 0; iobj < nObj; iobj++) {
        const ObjectInstance obj = objects[iobj];
        if (obj.primitiveInfo() == ObjectInstance::Sphere) {
            Sphere sp = Sphere();
            sp.transform(obj.modelMatrix());
            spheres.push_back(sp);
            spheresOBI.push_back(iobj);
        }
        else if (obj.primitiveInfo() == ObjectInstance::Square) {
            Square sq = Square();
            sq.transform(obj.modelMatrix());
            squares.push_back(sq);
            squaresOBI.push_back(iobj);
        } else {
            meshes.push_back(scene.mesh(obj.meshID()));
            meshesOBI.push_back(iobj);
        }
    }

    std::cout << "\nPosition camera : " << to_string(camOrigin) << std::endl;
    std::cout << "Target camera : " << to_string(camTarget) << std::endl;
    std::cout << "Vecteur vue : " << to_string(camTarget - camOrigin) << std::endl;

    std::cout << "\nChargement rendu...\n" << std::endl;
    for (unsigned int y = 0; y < height; y++)
    {
        for (unsigned int x = 0; x < width; x++)
        {
            modelreturn = glm::vec3(0.0f, 0.0f, 0.0f);
            pixelcam = glm::vec3(glm::inverse(matView) * glm::vec4(cam.cameraPlanPoint((float)x/(float)width, (float)y/(float)height), 1.0f));
            Ray raycam(camOrigin, glm::normalize(pixelcam - camOrigin));
            //std::cout << "Pixel " << x << "," << y << std::endl;
            renderedscene.pixel(x, y) = renderPixel(raycam, 3, 1.0f, -1/*, scene.lights()*/);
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
