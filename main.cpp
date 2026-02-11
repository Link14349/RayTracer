#include <iostream>
#include <fstream>

#include "window.h"
#include "rk4.h"
#include "object.h"
#include "scene.h"

float v = 1.0f;
float omega = 0.5f;

int main() {
    if (!Window::init()) return -1;

    Window window(800, 600, "Ray Tracing");
    window.compileShaders("./vertex_shader.glsl", "./fragment_shader.glsl");

    Scene scene;
    Camera camera;
    scene.bindCamera(&camera);
    window.useScene(&scene);

    // 加载纹理
    Texture* earthTexture = scene.addTexture("./image/earth.jpg");
    Texture* moonTexture = scene.addTexture("./image/moon.jpg");

    Sphere earth(glm::vec3(-1.5, 0, -6.0), 3.0, glm::vec3(M_PI / 180 * 23.5, -M_PI / 2, 0), -1, 0.8);
    Sphere moon(glm::vec3(3.0, 2.0, -5.0), 1.0, glm::vec3(0, 0, 0), -1, 0.5);
    Sphere len(glm::vec3(0, 0, -2), 1.0, glm::vec3(0, 0, 0), 0.5, 0.0);
    // moon.color = glm::vec3(0.2, 0.2, 0.2);
    len.color = glm::vec3(0, 0, 0);
    earth.color = glm::vec3(0.2, 0.2, 0.7);
    moon.bindTexture(moonTexture);
    earth.bindTexture(earthTexture);
    scene.addSphere(&earth);
    scene.addSphere(&moon);
    scene.addSphere(&len);

    window.registerUpdate([&camera, &moon, &earth, &scene](float t, float dt) {
        earth.euler.z += dt * 0.5;
    });

    window.registerEvent(Event(GLFW_KEY_W, [&camera](float t, float dt) {
        glm::mat2 rot = camera.rotatePsi();
        camera.theta += omega * dt * rot[0][0];
        camera.phi += omega * dt * rot[0][1] / cos(camera.theta);
        camera.psi -= omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_S, [&camera](float t, float dt) {
        glm::mat2 rot = camera.rotatePsi();
        camera.theta -= omega * dt * rot[0][0];
        camera.phi -= omega * dt * rot[0][1] / cos(camera.theta);
        camera.psi += omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_A, [&camera](float t, float dt) {
        glm::mat2 rot = camera.rotatePsi();
        camera.theta += omega * dt * rot[1][0];
        camera.phi += omega * dt * rot[1][1] / cos(camera.theta);
        camera.psi -= omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_D, [&camera](float t, float dt) {
        glm::mat2 rot = camera.rotatePsi();
        camera.theta -= omega * dt * rot[1][0];
        camera.phi -= omega * dt * rot[1][1] / cos(camera.theta);
        camera.psi += omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_Q, [&camera](float t, float dt) {
        camera.psi -= omega * dt;
    }));
    window.registerEvent(Event(GLFW_KEY_E, [&camera](float t, float dt) {
        camera.psi += omega * dt;
    }));

    glm::vec3 forward(0, 0, -1);
    glm::vec3 right(1, 0, 0);
    window.registerEvent(Event(GLFW_KEY_UP, [&camera, forward](float t, float dt) {
        camera.pos += v * dt * camera.transform() * forward;
    }));
    window.registerEvent(Event(GLFW_KEY_DOWN, [&camera, forward](float t, float dt) {
        camera.pos -= v * dt * camera.transform() * forward;
    }));
    window.registerEvent(Event(GLFW_KEY_LEFT, [&camera, right](float t, float dt) {
        camera.pos -= v * dt * camera.transform() * right;
    }));
    window.registerEvent(Event(GLFW_KEY_RIGHT, [&camera, right](float t, float dt) {
        camera.pos += v * dt * camera.transform() * right;
    }));
    window.registerEvent(Event(GLFW_KEY_ESCAPE, [](float t, float dt) {
        Window::terminate();
        exit(0);
    }));
    window.activate();

    Window::terminate();
    return 0;
}