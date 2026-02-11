#include "window.h"
#include "texture.h"
#include "scene.h"

Window::Window(int w, int h, const char* t) : width(w), height(h), title(t) {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        window = glfwCreateWindow(800, 600, title, NULL, NULL);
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

void Window::activate() {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    int width, height, nrChannels;
    unsigned char *data = stbi_load("./image/earth.jpg", &width, &height, &nrChannels, 0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    stbi_image_free(data);

    glfwMakeContextCurrent(window);
    float lastFrame = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // 处理事件
        glfwPollEvents();
        for (const auto& e : events) {
            if (glfwGetKey(window, e.key) == e.type) {
                e.function(deltaTime);
            }
        }

        // 执行渲染
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
        glUniform1i(glGetUniformLocation(program, "u_texture"), 0);
        glUniform2f(glGetUniformLocation(program, "u_resolution"), (float)width, (float)height);

        glUniform3f(glGetUniformLocation(program, "u_cameraPos"), scene->camera->pos.x, scene->camera->pos.y, scene->camera->pos.z);
        GLint matrixLoc = glGetUniformLocation(program, "transform");
        glUniformMatrix3fv(
            matrixLoc,          // Uniform 变量的位置
            1,                  // 矩阵的数量（只传一个就填 1）
            GL_FALSE,           // 是否转置。GLM 是列主序，GLSL 也是，所以填 GL_FALSE
            glm::value_ptr(scene->camera->transform()) // 数据的首地址
        );

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glfwSwapBuffers(window);
    }
}

Window::~Window(){
    // delete manager;
}