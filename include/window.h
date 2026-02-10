#ifndef __WINDOW_H__
#define __WINDOW_H__

#define GL_SILENCE_DEPRECATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <stdexcept>

class Window {
private:
    static unsigned int compileShader(unsigned int type, const char* source) {
        unsigned int s = glCreateShader(type);
        glShaderSource(s, 1, &source, NULL);
        glCompileShader(s);
        return s;
    };
public:
    static int init() {
        return glfwInit();
    }
    static void terminate() {
        glfwTerminate();
    }
    Window(int w, int h, const char* t) : width(w), height(h), title(t) {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        window = glfwCreateWindow(800, 600, "Mac RayTracing GLEW", NULL, NULL);
        if (!window) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }
        glfwMakeContextCurrent(window);

        glewExperimental = GL_TRUE; // 保证在 Core Profile 下加载所有函数
        GLenum err = glewInit();
        if (GLEW_OK != err) {
            throw std::runtime_error("Failed to initialize GLEW: " + std::string((const char*)glewGetErrorString(err)));
        }

        program = glCreateProgram();

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
    }

    void activate() {
        glfwMakeContextCurrent(window);
        while (!glfwWindowShouldClose(window)) {
            glfwGetFramebufferSize(window, &width, &height);
            glViewport(0, 0, width, height);
            glClear(GL_COLOR_BUFFER_BIT);
            glUseProgram(program);
            glUniform2f(glGetUniformLocation(program, "u_resolution"), (float)width, (float)height);
            glUniform1f(glGetUniformLocation(program, "u_time"), (float)glfwGetTime());
            glBindVertexArray(VAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
private:
    static std::string readFile(const std::string& filePath) {
        // 1. 以 binary 模式打开，ate 模式让指针直接跳到文件末尾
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
private:
    static const float vertices[18];
    unsigned int VAO, VBO;

    int width, height;
    const char* title;
    GLFWwindow* window;
    unsigned int program;

    unsigned int vs;// vertex shader
    unsigned int fs;// fragment shader
};

const float Window::vertices[18] = {
    -1.0f,  1.0f, 0.0f,
    -1.0f, -1.0f, 0.0f,
     1.0f, -1.0f, 0.0f,
    -1.0f,  1.0f, 0.0f,
     1.0f, -1.0f, 0.0f,
     1.0f,  1.0f, 0.0f
};

#endif