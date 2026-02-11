#include <iostream>
#include <fstream>

#include "window.h"
#include "rk4.h"
#include "object.h"
#include "scene.h"

float v = 1.0f;
float omega = 0.5f;

// Sphere spheres[2];
// spheres[0] = Sphere(-1, 1.0, -1, 0, vec3(0, 0.0, -1.0), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));
// spheres[1] = Sphere(-1, 100.0, -1, 0.5, vec3(0.0, -101.0, 0.0), vec3(0, 0, 0), vec3(0.2, 0.2, 0.2));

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
    window.registerEvent(Event(GLFW_KEY_W, [&camera](float dt) {
        glm::mat2 rot = camera.rotatePsi();
        // Dir dir(camera.theta, camera.phi, camera.psi, omega * rot[0][0], omega * rot[0][1] / cos(camera.theta), 0);
        // Dir final = rk4(dir, 0, dt);
        // camera.theta = final.theta;
        // camera.phi = final.phi;
        // camera.psi = final.psi;
        camera.theta += omega * dt * rot[0][0];
        camera.phi += omega * dt * rot[0][1] / cos(camera.theta);
        camera.psi -= omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_S, [&camera](float dt) {
        glm::mat2 rot = camera.rotatePsi();
        // Dir dir(camera.theta, camera.phi, camera.psi, -omega * rot[0][0], -omega * rot[0][1] / cos(camera.theta), 0);
        // Dir final = rk4(dir, 0, dt);
        // camera.theta = final.theta;
        // camera.phi = final.phi;
        // camera.psi = final.psi;
        camera.theta -= omega * dt * rot[0][0];
        camera.phi -= omega * dt * rot[0][1] / cos(camera.theta);
        camera.psi += omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_A, [&camera](float dt) {
        glm::mat2 rot = camera.rotatePsi();
        // Dir dir(camera.theta, camera.phi, camera.psi, omega * rot[1][0], omega * rot[1][1] / cos(camera.theta), 0);
        // Dir final = rk4(dir, 0, dt);
        // camera.theta = final.theta;
        // camera.phi = final.phi;
        // camera.psi = final.psi;
        camera.theta += omega * dt * rot[1][0];
        camera.phi += omega * dt * rot[1][1] / cos(camera.theta);
        camera.psi -= omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_D, [&camera](float dt) {
        glm::mat2 rot = camera.rotatePsi();
        // Dir dir(camera.theta, camera.phi, camera.psi, -omega * rot[1][0], -omega * rot[1][1] / cos(camera.theta), 0);
        // Dir final = rk4(dir, 0, dt);
        // camera.theta = final.theta;
        // camera.phi = final.phi;
        // camera.psi = final.psi;
        camera.theta -= omega * dt * rot[1][0];
        camera.phi -= omega * dt * rot[1][1] / cos(camera.theta);
        camera.psi += omega * dt * rot[0][1] * tan(camera.theta);
    }));
    window.registerEvent(Event(GLFW_KEY_Q, [&camera](float dt) {
        camera.psi -= omega * dt;
    }));
    window.registerEvent(Event(GLFW_KEY_E, [&camera](float dt) {
        camera.psi += omega * dt;
    }));

    glm::vec3 forward(0, 0, -1);
    glm::vec3 right(1, 0, 0);
    window.registerEvent(Event(GLFW_KEY_UP, [&camera, forward](float dt) {
        camera.pos += v * dt * camera.transform() * forward;
    }));
    window.registerEvent(Event(GLFW_KEY_DOWN, [&camera, forward](float dt) {
        camera.pos -= v * dt * camera.transform() * forward;
    }));
    window.registerEvent(Event(GLFW_KEY_LEFT, [&camera, right](float dt) {
        camera.pos -= v * dt * camera.transform() * right;
    }));
    window.registerEvent(Event(GLFW_KEY_RIGHT, [&camera, right](float dt) {
        camera.pos += v * dt * camera.transform() * right;
    }));
    window.registerEvent(Event(GLFW_KEY_ESCAPE, [](float dt) {
        Window::terminate();
        exit(0);
    }));
    window.activate();

    Window::terminate();
    return 0;
}