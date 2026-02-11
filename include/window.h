#ifndef __WINDOW_H__
#define __WINDOW_H__

#define GL_SILENCE_DEPRECATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "stb_image.h"

#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector>

#include "camera.h"
#include "event.h"

class Texture;
class TextureManager;
class Scene;

class Window {
    friend class Scene;
private:
    static unsigned int compileShader(unsigned int type, const char* source) {
        unsigned int s = glCreateShader(type);
        glShaderSource(s, 1, &source, NULL);
        glCompileShader(s);
        int success;
        char infoLog[512];
        glGetShaderiv(s, GL_COMPILE_STATUS, &success);

        if (!success) {
            // 2. 如果失败，获取详细错误日志
            glGetShaderInfoLog(s, 512, NULL, infoLog);
            std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
        return s;
    };
public:
    static int init() {
        return glfwInit();
    }
    static void terminate() {
        glfwTerminate();
    }
    Window(int w, int h, const char* t);
    ~Window();

    void activate();
    void useScene(Scene* s);
private:
    static std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath, std::ios::binary | std::ios::ate);
        if (!file) {
            throw std::runtime_error("Failed to open file: " + filePath);
        }
        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);

        std::string content;
        content.reserve(size);

        content.assign((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());

        return content;
    }
    void compileVertexShader(const char* source) {
        vs = compileShader(GL_VERTEX_SHADER, source);
        glAttachShader(program, vs);
    }
    void compileFragmentShader(const char* source) {
        fs = compileShader(GL_FRAGMENT_SHADER, source);
        glAttachShader(program, fs);
    }
public:
    void compileShaders(const char* vs_path, const char* fs_path) {
        compileVertexShader(readFile(vs_path).c_str());
        compileFragmentShader(readFile(fs_path).c_str());
        glLinkProgram(program);
    }
    // void bindCamera(Camera* cam) {
    //     camera = cam;
    // }

    void registerEvent(const Event& e) {
        events.push_back(e);
    }
    void registerUpdate(std::function<void(float, float)> func) {
        updates.push_back(func);
    }
private:
    static inline const float vertices[18] = {
        -1.0f,  1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f,
        1.0f, -1.0f, 0.0f,
        -1.0f,  1.0f, 0.0f,
        1.0f, -1.0f, 0.0f,
        1.0f,  1.0f, 0.0f
    };
    unsigned int VAO, VBO;
    unsigned int program;
    unsigned int vs;// vertex shader
    unsigned int fs;// fragment shader

    Scene* scene;

    int width, height;
    const char* title;
    GLFWwindow* window;
    // Camera* camera;

    std::vector<Event> events;
    std::vector<std::function<void(float, float)> > updates;
};

#endif