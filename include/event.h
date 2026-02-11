#ifndef __EVENT_H__
#define __EVENT_H__ 

// #define GL_SILENCE_DEPRECATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Event {
public:
    int key;
    int type;// PRESSED, RELEASED, REPEATED
    std::function<void(float, float)> function;// function(deltaTime): deltaTime in seconds: 帧率间隔

    Event(int key, std::function<void(float, float)> function, int type = GLFW_PRESS) : key(key), type(type), function(function) {}
};

#endif// __EVENT_H__