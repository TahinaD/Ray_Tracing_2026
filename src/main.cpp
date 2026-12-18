// -------------------------------------------
// based on gMini : a minimal OpenGL/GLUT
// application for 3D graphics.
// Copyright (C) 2006-2026 Tamy Boubekeur,
// Noura Faraj, Nicolas Lutz
// All rights reserved.
// -------------------------------------------

// -------------------------------------------
// This code is not entirely clean
// (too many global variables for instance,
// structures in main.cpp), it is
// for learning purposes only.
// -------------------------------------------

#include <iostream>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>

#include <float.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>

#include "application.h"

// ------------------------------------
// GLUT function implementations
// GLUT is an OpenGL helper which allows to create window systems for OpenGL applications,
// implementing both display and input management.
// GLUT requires several functions to be given as function pointers to determine its behaviour,
// such as how to draw, what to do when nothing happens, how to handle keys or mouse movement.
// ------------------------------------

Scene g_mainScene;

// ------------------------------------

int main(int argc, char ** argv)
{
    if (argc > 2) {
        exit (EXIT_FAILURE);
    }

    //Creating the dictionary of the scene
    Mesh sphereMesh;
    sphereMesh.load("data/unit_sphere_n.off");
    Scene::MeshID sphereID = g_mainScene.addMesh(sphereMesh);

    Mesh squareMesh;
    squareMesh.load("data/unit_square_n.off");
    Scene::MeshID squareID = g_mainScene.addMesh(squareMesh);

    /*Mesh elephantMesh;
    elephantMesh.load("data/elephant_n.off");
    Scene::MeshID elephantID = g_mainScene.addMesh(elephantMesh);*/

    DirectionalPhongLight light(glm::vec3(0.5f,-1.3f,-4.3f), glm::vec3(0.6f, 0.0f, 0.05f), glm::vec3(0.0f, 1.0f, 0.7f), glm::vec3(1.0f, 1.0f, 1.0f));
    //DirectionalPhongLight lightSide(glm::vec3(0.5f,0.5f,0.0f), glm::vec3(0.0f, 0.0f, 0.1f), glm::vec3(0.8f, 0.0f, 0.5f), glm::vec3(0.0f, 1.0f, 0.6f));
    Scene::LightID lightID = g_mainScene.addLight(light);
    //Scene::LightID lightSideID = g_mainScene.addLight(lightSide);

    //Creating the scene
    g_mainScene.camera().zoom(0.5);
    ObjectInstance sphereInstance(sphereID, ObjectInstance::Sphere);
    ObjectInstance glassBallInstance(sphereID, ObjectInstance::Sphere);
    ObjectInstance squareInstance(squareID, ObjectInstance::Square);
    ObjectInstance mirrorInstance(squareID, ObjectInstance::Square);
    //ObjectInstance elephantInstance(elephantID, ObjectInstance::Mesh);

    squareInstance.setScaling(glm::vec3(5.0f, 5.0f, 1.0f));
    squareInstance.setRotation(glm::vec3(-M_PI/2.0f, 0.0f, 0.f));
    squareInstance.setTranslation(glm::vec3(0.f, -1.0f, 0.0f));

    mirrorInstance.setScaling(glm::vec3(10.0f, 5.0f, 1.0f));
    mirrorInstance.setRotation(glm::vec3(0.0f, M_PI/4.0f, 0.f));
    mirrorInstance.setTranslation(glm::vec3(-3.0f, 1.0f, -3.0f));

    //glassBallInstance.setScaling(glm::vec3(1.5f, 1.5f, 1.5f));
    glassBallInstance.setTranslation(glm::vec3(0.0f, 0.0f, 2.0f));

    squareInstance.setPhongMaterial(glm::vec3(1.0f, 0.0f, 1.0f), glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(1.0f, 0.0f, 1.0f), 20.0f);
    sphereInstance.setPhongMaterial(glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), 30.0f);
    glassBallInstance.setPhongMaterial(glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), glm::vec3(1.0f, 1.0f, 1.0f), 50.0f);
    mirrorInstance.setPhongMaterial(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f), 1.0f);
    
    glassBallInstance.setReflexionIndex(0.8f);
    mirrorInstance.setReflexionIndex(1.0f);

    glassBallInstance.setTransparence(true);
    glassBallInstance.setRefractionIndex(1.5f);

    Scene::ObjectInstanceID sphereInstanceID = g_mainScene.uploadObjectInstance(sphereInstance);
    Scene::ObjectInstanceID squareInstanceID = g_mainScene.uploadObjectInstance(squareInstance);
    Scene::ObjectInstanceID mirrorInstanceID = g_mainScene.uploadObjectInstance(mirrorInstance);
    Scene::ObjectInstanceID glassBallInstanceID = g_mainScene.uploadObjectInstance(glassBallInstance);

    /*elephantInstance.setScaling(glm::vec3(3.0f, 3.0f, 3.0f));
    Scene::ObjectInstanceID elephantInstanceID = g_mainScene.uploadObjectInstance(elephantInstance);*/

    //ObjectInstance &square = g_mainScene.objectInstance(squareInstanceID); //If you want to retrive a reference to the object after it has been uploaded
    //ObjectInstance &sphere = g_mainScene.objectInstance(sphereInstanceID);
    Application app(argc, argv);
    app.setScene(&g_mainScene);

    glutMainLoop ();

    return EXIT_SUCCESS;
}

