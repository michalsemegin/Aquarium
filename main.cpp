#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <chrono>
#include "Renderer.hpp"
#include "Shader.hpp"
#include "MultiMeshModel.hpp"
#include "Texture.hpp"
#include "Floor.hpp"
#include "Camera.hpp"
#include "FishFactory.hpp"
#include "other.hpp"


// zmienne globalne
float aspectRatio = 1.0f;
Camera camera1(glm::vec3(-8.0f, 2.5f, 0.0f), glm::vec3(0, 1, 0), 0.0f, -25.0f);
Camera camera2(glm::vec3(0.0f, 2.5f, -8.0f), glm::vec3(0, 1, 0), 90.0f, -25.0f);
Camera camera3(glm::vec3(0.0f, 2.5f,  8.0f), glm::vec3(0, 1, 0), -90.0f, -25.0f);
Camera camera4(glm::vec3(8.0f, 2.5f,  0.0f), glm::vec3(0, 1, 0), 180.0f, -25.0f);
Camera* activeCamera = &camera1;
auto startTime = std::chrono::high_resolution_clock::now();

// callback
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Camera** camPtr = static_cast<Camera**>(glfwGetWindowUserPointer(window));
    if (action == GLFW_PRESS && camPtr) {
        if (key == GLFW_KEY_1) *camPtr = &camera1;
        if (key == GLFW_KEY_2) *camPtr = &camera2;
        if (key == GLFW_KEY_3) *camPtr = &camera3;
        if (key == GLFW_KEY_4) *camPtr = &camera4;
    }
}

// resize callback
void windowResizeCallback(GLFWwindow* window, int width, int height) {
    if (height == 0) return;
    aspectRatio = static_cast<float>(width) / height;
    glViewport(0, 0, width, height);
}

// tworzenie podłogi
void drawFloor(Floor& floor, Shader& shader) {
    shader.Bind();
    shader.SetUniform1i("u_Texture", 0); // przypisz teksturę do slotu 0

    glm::mat4 view = activeCamera->GetViewMatrix();
    
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);

    floor.Draw(shader, view, projection);
}

// rysowanie kamieni i roślin
void drawThingsOnFloor(MultiMeshModel& things, Shader& shader, Texture& texture,
                       std::vector<std::string>& names, std::vector<glm::vec3>& positions) {
    shader.Bind();
    texture.Bind(0);
    shader.SetUniform1i("u_Texture", 0);
    
    glm::mat4 view = activeCamera->GetViewMatrix();
    shader.SetUniformMat4f("u_View", view);
    
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    shader.SetUniformMat4f("u_Projection", projection);
        
    for (int i = 0; i < names.size(); ++i) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), positions[i]);
        model = glm::scale(model, glm::vec3(0.3f));
        things.SetModelMatrix(names[i], model);
        things.DrawPart(names[i], shader);
    }
}

// tworzenie sceny
void drawScene(
    Shader& shader, Floor& floor,
    MultiMeshModel& rocks, Texture& rockTex,
    MultiMeshModel& plants, Texture& plantTex,
    std::vector<Fish>& fishes, float aspectRatio,
    float deltaTime, float globalTime, Texture& causticsTex
) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
    glm::mat4 view = activeCamera->GetViewMatrix();

    shader.Bind();
    shader.SetUniform1f("u_Time", globalTime);  // do animacji ładnej podłogi
    shader.SetUniform3f("u_ViewPos", activeCamera->GetPosition());
    causticsTex.Bind(1);

    drawFloor(floor, shader);
    drawThingsOnFloor(rocks, shader, rockTex, rockNames, rockPositions);
    drawThingsOnFloor(plants, shader, plantTex, plantNames, plantPositions);

    for (auto& fish : fishes) {
        fish.Update(deltaTime, rockPositions, plantPositions);
        fish.Draw(shader, view, projection);
    }
}

int main() {
    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(500, 500, "Rybki", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW init failed" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetWindowUserPointer(window, &activeCamera);
    glfwSetFramebufferSizeCallback(window, windowResizeCallback);

    // Wczytanie tekstur i modeli
    Floor floor("res/textures/sand.jpg");
    Texture causticsTex("res/textures/Caustics1.png");
    Texture rockTex("res/textures/rock.jpg");
    MultiMeshModel rocks("res/model/rocks.obj");
    Texture plantTex("res/textures/plant.jpg");
    MultiMeshModel plants("res/model/plants.obj");

    Shader shader("res/shaders/basicV4.shader");
    shader.Bind();
    shader.SetUniform1i("u_Caustics", 1);
    shader.SetUniform3f("u_LightPos", 0.0f, 3.0f, 0.0f);
    shader.SetUniform3f("u_LightColor", 3.0f, 3.0f, 3.0f);
    shader.SetUniform3f("u_FogColor", 0.0f, 0.2f, 0.3f);
    shader.SetUniform1f("u_FogStart", 5.0f);
    shader.SetUniform1f("u_FogEnd", 20.0f);

    FishFactory fishFactory("res/model/rekinV3.obj", {
        "res/textures/rybaTxt7.jpg",
        "res/textures/rybaTxt8.jpg",
        "res/textures/rybaTxt9.jpg",
        "res/textures/rybaTxt10.jpg",
        "res/textures/rybaTxt11.jpg",
        "res/textures/rybaTxt12.jpg"
    });
    std::vector<Fish> fishes;
    for (int i = 0; i < 15; ++i) fishes.push_back(fishFactory.CreateRandomFish());

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        double deltaTime = glfwGetTime();
        glfwSetTime(0);

        float globalTime = std::chrono::duration<float>(
            std::chrono::high_resolution_clock::now() - startTime).count();

        drawScene(shader, floor, rocks, rockTex, plants, plantTex, fishes, aspectRatio, deltaTime, globalTime, causticsTex);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
