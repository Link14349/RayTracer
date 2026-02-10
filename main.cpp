#include <iostream>
#include <fstream>

#include "window.h"

int main() {
    if (!Window::init()) return -1;

    Window window(800, 600, "Ray Tracing");

    window.compileShaders("../vertex_shader.glsl", "../fragment_shader.glsl");

    window.activate();

    Window::terminate();
    return 0;
}