#include "mesh.h"

Mesh::Mesh() :
    m_positions(),
    m_normals(),
    m_triangles()
{}

void Mesh::load(std::string const &filename, bool load_normals)
{
    openOFF(filename, m_positions, m_normals, m_triangles, load_normals);
}

void Mesh::initTriangleMesh()
{
    std::vector<glm::vec3> positionData
    {
        glm::vec3(-1.0f, -1.0f, 0.0f),
        glm::vec3(1.0f, -1.0f, 0.0f),
        glm::vec3(1.0f,  1.0f, 0.0f),
    };

    std::vector<glm::vec3> colorData
    {
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
    };

    m_positions = positionData;
    m_normals = colorData;
    m_triangles.push_back( Triangle(0,1,2) );
}

const std::vector<glm::vec3> &Mesh::positions() const
{
    return m_positions;
}

const std::vector<glm::vec3> &Mesh::normals() const
{
    return m_normals;
}

const std::vector<Triangle> &Mesh::triangles() const
{
    return m_triangles;
}

Intersection Mesh::MollerTrumbore(Ray ray, unsigned long index)
{
    Intersection inter;
    Triangle triangle = m_triangles[index];
    float epsilon = 0.005f;
    glm::vec3 rayDir = ray.getDirVector(), rayO = ray.pointOnRay(0);
    glm::vec3 normal = (m_normals[triangle[0]] + m_normals[triangle[1]] + m_normals[triangle[2]]) * (1.0f/3.0f);

    if (glm::dot(normal, rayDir) > 0)
        return inter;

    glm::vec3 v1 = m_positions[triangle[0]];
    glm::vec3 v12 = m_positions[triangle[1]] - v1;
    glm::vec3 v13 = m_positions[triangle[2]] - v1;
        
    glm::vec3 rayCrossv13 = glm::cross(rayDir, v13);
    float det = glm::dot(v12, rayCrossv13);

    if (glm::abs(det) < epsilon) 
        return inter; // Ray is parallel to triangle

    glm::vec3 v1O = rayO - v1;
    float u = 1.0 / det * glm::dot(v1O, rayCrossv13);

    if (u < -epsilon || u - 1 > epsilon)
        return inter;

    glm::vec3 v1OCrossv12 = glm::cross(v1O, v12);
    float v = 1.0 / det * glm::dot(rayDir, v1OCrossv12);

    if (v < -epsilon || u + v - 1 > epsilon)
        return inter;
    // The ray line intersects with the triangle.
    // We compute t to find where on the ray the intersection is.
    float t = 1.0 / det * glm::dot(v13, v1OCrossv12);

    if (t > epsilon) // Ray intersection
        return Intersection(true, t, normal);
    else // This means that there is a line intersection but not a ray intersection.
        return inter;
}

Intersection Mesh::intersect(Ray ray)
{
    Intersection inter;
    for (unsigned long index = 0; index < m_triangles.size(); index++) {
        inter = MollerTrumbore(ray, index);
        if (inter.intersectionExists())
            return inter;
    }
    return inter;
}
