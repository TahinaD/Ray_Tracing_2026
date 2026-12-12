#include "raytracingrenderer.h"


RayTracingRenderer::RayTracingRenderer()
{

}

glm::vec3 computePhong(ObjectInstance::PrimitiveInfo info, const ObjectInstance &obj, glm::vec3 N, glm::vec3 V, DirectionalPhongLight sceneLight)
{
    PhongMaterial material = obj.phongMaterial();
    glm::mat4 matModel = obj.modelMatrix();
    //std::cout << glm::to_string(matModel) << std::endl;
    //std::cout << glm::to_string(obj.scaling());
    glm::vec3 transformed_normal = glm::normalize(glm::vec3(glm::transpose(glm::inverse(matModel)) * glm::vec4(N, 0.0f)));
    glm::vec3 Ia = sceneLight.ambient * material.getAmbient();
    glm::vec3 L = glm::normalize(-sceneLight.orientation);
    float dot_prod = std::max(glm::dot(L, transformed_normal), 0.0f);
    glm::vec3 Id = sceneLight.diffuse * material.getDiffuse() * dot_prod;
    glm::vec3 R = glm::reflect(-L, transformed_normal);
    dot_prod = std::max(glm::dot(R, glm::normalize(V)), 0.0f);
    glm::vec3 Is = sceneLight.specular * material.getSpecular() * std::pow(dot_prod, material.getn());
    //std::cout << (float)pow(dot_prod, material.getn()) << ".." << Is[0] << " ";
    return Ia + Id + Is;
}

glm::vec3 RayTracingRenderer::renderPixel(Ray raycam, std::vector<DirectionalPhongLight> sceneLights)
{
    Intersection intersectObj;
    float distance = 1000.0f;
    glm::vec3 normal;
    bool hit = false;
    ObjectInstance::PrimitiveInfo type = ObjectInstance::Sphere;
    int iCloseSp = -1, iCloseSq = -1, iCloseM = -1;

    for(unsigned int isp = 0 ; isp < spheres.size(); ++isp) {
        intersectObj = spheres[isp].intersect(raycam);
        //std::cout << "Sphere dist " << intersectObj.distanceOriginToIntersection();
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            iCloseSp = isp;
        }
    }

    for (unsigned int isq = 0 ; isq < squares.size(); ++isq) {
        intersectObj = squares[isq].intersect(raycam);
        //std::cout << ", Square dist " << intersectObj.distanceOriginToIntersection() << std::endl;
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            //std::cout << "Prev : " << distance << " new : " << intersectObj.distanceOriginToIntersection() << std::endl;
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            type = ObjectInstance::Square;
            iCloseSq = isq;
        }
    }

    for(unsigned int im = 0 ; im < meshes.size(); ++im) {
        intersectObj = meshes[im].intersect(raycam);
        if (intersectObj.intersectionExists() && intersectObj.distanceOriginToIntersection() < distance) {
            hit = true;
            distance = intersectObj.distanceOriginToIntersection();
            normal = intersectObj.normalIntersect();
            type = ObjectInstance::Mesh;
            iCloseM = im;
        }
    }

    if (hit) {
        if (type == ObjectInstance::Sphere)
            return computePhong(type, spheres[iCloseSp].getOI(), normal, raycam.getDirVector(), sceneLights[0]);
        if (type == ObjectInstance::Square)
            return computePhong(type, squares[iCloseSq].getOI(), normal, raycam.getDirVector(), sceneLights[0]);
        if (type == ObjectInstance::Mesh)
               return computePhong(type, meshesOBI[iCloseM], normal, raycam.getDirVector(), sceneLights[0]);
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

    //std::cout << scene.lights().size() << std::endl;

    for (unsigned int y = 0; y < height; y++)
    {
        for (unsigned int x = 0; x < width; x++)
        {
            modelreturn = glm::vec3(0.0f, 0.0f, 0.0f);
            pixelcam = glm::vec3(glm::inverse(matView) * glm::vec4(cam.cameraPlanPoint((float)x/(float)width, (float)(y)/(float)height), 1.0f));
            Ray raycam(camOrigin, glm::normalize(pixelcam - camOrigin));
            //std::cout << "Pixel " << x << "," << y << std::endl;
            renderedscene.pixel(x, y) = renderPixel(raycam, scene.lights());
            //std::cout << renderedscene.pixel(x, y)[0] << "," << renderedscene.pixel(x, y)[1] << "," << renderedscene.pixel(x, y)[2] << " ";
        }
        //std::cout << " " << std::endl;
    }
    return renderedscene;
}
