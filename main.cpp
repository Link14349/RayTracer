#include <iostream>
#include <fstream>

#include "window.h"
#include "rk4.h"

float v = 1.0f;
float omega = 0.5f;

class Dir {
public:
    Dir(float t = 0, float p = 0, float ps = 0, float dt = 0, float dp = 0, float dps = 0) : phi(p), theta(t), psi(ps), dphi(dp), dtheta(dt), dpsi(dps) {} 
    float theta, phi, psi;
    float dtheta, dphi, dpsi;
    float max() {
        return std::max(std::max(std::max(dphi, dtheta), dpsi), std::max(std::max(phi, theta), psi));
    }
    Dir operator*(float k) const {
        return Dir(theta * k, phi * k, psi * k, dtheta * k, dphi * k, dpsi * k);
    }
    Dir operator+(const Dir& dir) const {
        return Dir(theta + dir.theta, phi + dir.phi, psi + dir.psi, dtheta + dir.dtheta, dphi + dir.dphi, dpsi + dir.dpsi);
    }
    Dir operator/(const Dir& dir) const {
        return Dir(theta / dir.theta, phi / dir.phi, psi / dir.psi, dtheta / dir.dtheta, dphi / dir.dphi, dpsi / dir.dpsi);
    }
    Dir& operator+=(const Dir& dir) {
        theta += dir.theta;
        phi += dir.phi;
        psi += dir.psi;
        dtheta += dir.dtheta;
        dphi += dir.dphi;
        dpsi += dir.dpsi;
        return *this;
    }
};

Dir operator*(float k, const Dir& dir) {
    return Dir(dir.theta * k, dir.phi * k, dir.psi * k, dir.dtheta * k, dir.dphi * k, dir.dpsi * k);
}

RK4<Dir> rk4([](const Dir& dir, float t) {
    float c = cos(dir.psi), s = sin(dir.psi);
    Dir state(dir.dtheta, dir.dphi, -sin(dir.theta) * dir.dphi);
    state.dtheta = -state.psi * cos(dir.theta) * dir.dphi;
    state.dphi = state.dpsi * dir.dtheta / cos(dir.theta) + tan(dir.theta) * dir.dtheta * dir.dphi;
    return state;
});

int main() {
    if (!Window::init()) return -1;

    Window window(800, 600, "Ray Tracing");
    Camera camera;
    window.bindCamera(&camera);
    window.compileShaders("../vertex_shader.glsl", "../fragment_shader.glsl");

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