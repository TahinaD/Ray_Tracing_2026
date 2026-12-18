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
        if (intersectObj.intersectionExists() && !objects[spheresOBI[isp]].isTransparent()) return true;
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(fromObject);
        if (intersectObj.intersectionExists() && !objects[squaresOBI[isq]].isTransparent()) return true;
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(fromObject);
        if (intersectObj.intersectionExists() && !objects[meshesOBI[im]].isTransparent()) return true;
    }

    return false;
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

glm::vec3 computeRefract(glm::vec3 incidentRay, glm::vec3 normal, float nInc, float nRefract, float cosInc, bool & refractPossible)
{
    float ratioN = nInc/nRefract;
    float sinInc = std::sqrt(1 - cosInc*cosInc);
    //std::cout << "nInc * sinInc : " << nInc * sinInc << ", sinInc : " << sinInc << std::endl;
    refractPossible = (nInc * sinInc <= 1.0f);
    if (!refractPossible)
        return glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 incPerp = ratioN * (incidentRay + cosInc*normal);
    return incPerp - glm::sqrt(1 - glm::dot(incPerp, incPerp)) * normal;
}

glm::vec3 RayTracingRenderer::renderPixel(Ray raycam, int rebondsMax, float nOut, int fieldIndex, std::vector<DirectionalPhongLight> sceneLights, bool addPhong)
{
    if (rebondsMax < 0)
        return glm::vec3(0.0f, 0.0f, 0.0f);
    
    Intersection intersectObj;
    glm::vec3 dirReflect, contact, contribReflect, refractRay, contribRefract, result;
    glm::vec3 rayDir = raycam.getDirVector(), normal = glm::vec3(0.0f, 0.0f, 0.0f);
    //glm::vec3 color;
    float reflectIndex, refractIndex, nInc, nRefr, cosInc, reflectSchlick = 0.0f, distance = 1000.0f;
    bool refractExist = false, hit = false;
    int iCloseObj = -1;

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            //std::cout << "Sphere touche : " << isp << ", rebond : " << rebondsMax << std::endl;
            hit = changeClosest(iCloseObj, spheresOBI[isp], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
        }
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            //std::cout << "Carre touche : " << isq << ", rebond : " << rebondsMax << std::endl;
            hit = changeClosest(iCloseObj, squaresOBI[isq], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
        }
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance)
            hit = changeClosest(iCloseObj, meshesOBI[im], distance, intersectObj.distanceOriginToIntersection(), normal, intersectObj.normalIntersect());
    }

    if (hit) {
        reflectIndex = objects[iCloseObj].reflexionIndex();
        if (reflectIndex == 0.0f) {
            //std::cout << "Objet opaque : " << iCloseObj << std::endl;
            if (addPhong)
                return computePhong(objects[iCloseObj], normal, -rayDir, raycam.pointOnRay(distance - 0.005f), sceneLights[0]);
            else
                return glm::vec3(0.0f, (float)(iCloseObj+1)/(float)nObj, (float)(iCloseObj+1)/(float)nObj);
        }

        dirReflect = glm::reflect(rayDir, normal);
        contact = raycam.pointOnRay(distance);
        //contribReflect = renderPixel(Ray(contact - 0.005f*rayDir, dirReflect), rebondsMax-1, nOut, fieldIndex, sceneLights, addPhong);
        if (objects[iCloseObj].isTransparent()) {
            refractIndex = objects[iCloseObj].refractionIndex();
            nInc = (fieldIndex == iCloseObj ? refractIndex : nOut);
            //std::cout << "Sortie d'objet ? " << (fieldIndex == iCloseObj) << "\n" << std::endl;
            nRefr = (fieldIndex == iCloseObj ? 1.0f : refractIndex);
            //std::cout << "nInc : " << nInc << ", nRefr : " << nRefr << std::endl;
            normal = (fieldIndex == iCloseObj ? -normal : normal);
            //std::cout << "Normal : " << to_string(normal) << ", rayDir : " << to_string(-rayDir) << std::endl;
            
            cosInc = glm::dot(glm::normalize(normal), glm::normalize(-rayDir));
            //reflectSchlick = objects[iCloseObj].schlickApprox(cosInc);
            refractRay = computeRefract(rayDir, normal, nInc, nRefr, cosInc, refractExist);
            //std::cout << "Inc ray : " << to_string(rayDir) << ", Refract ray : " << to_string(refractRay) << std::endl;
            if (refractExist) {
                //std::cout << "Refraction" << std::endl;
                contribRefract = renderPixel(Ray(contact + 0.005f*rayDir, refractRay), rebondsMax-1, nRefr, iCloseObj, sceneLights, addPhong);
            } else {
                //std::cout << "No refraction" << std::endl;
                contribRefract = glm::vec3(0.0f, 0.0f, 0.0f);
            }
            return contribRefract;
            //result = reflectSchlick*contribReflect + (1 - reflectSchlick)*contribRefract;
            //return glm::vec3(std::min(1.0f, result[0]), std::min(1.0f, result[1]), std::min(1.0f, result[2]));
        }
        //return reflectIndex * contribReflect;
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
            renderedscene.pixel(x, y) = renderPixel(raycam, 4, 1.0f, -1, scene.lights(), false);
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
