#include "scene.h"

void Scene::setup() {
    std::vector<Sphere::SphereStruct> sphereData;
    for (const auto& sphere : spheres) {
        sphereData.push_back(sphere->toStruct());
    }
    glGenBuffers(1, &tboBuffer);
    glBindBuffer(GL_TEXTURE_BUFFER, tboBuffer);
    glBufferData(GL_TEXTURE_BUFFER, sphereData.size() * sizeof(Sphere::SphereStruct), sphereData.data(), GL_STATIC_DRAW);

    glGenTextures(1, &tboTexture);
    glBindTexture(GL_TEXTURE_BUFFER, tboTexture);
    // 将 Buffer 关联到纹理，GL_RGBA32F 表示每个像素是 4 个 float (即一个 vec4)
    glTexBuffer(GL_TEXTURE_BUFFER, GL_RGBA32F, tboBuffer);
}

void Scene::bindTBO() {
    std::vector<Sphere::SphereStruct> sphereData;
    for (const auto& sphere : spheres) {
        sphereData.push_back(sphere->toStruct());
    }

    glActiveTexture(GL_TEXTURE1);
    glBindBuffer(GL_TEXTURE_BUFFER, tboBuffer);

    // 2. 更新数据
    // 参数：目标, 偏移量, 字节大小, 数据指针
    glBufferSubData(GL_TEXTURE_BUFFER, 0, sphereData.size() * sizeof(Sphere::SphereStruct), sphereData.data());

    // 3. 解绑（可选）
    glBindBuffer(GL_TEXTURE_BUFFER, 0);
    glBindTexture(GL_TEXTURE_BUFFER, tboTexture);
    glUniform1i(glGetUniformLocation(program, "sphereBuffer"), 1); // 绑定到 0 号纹理单元
    glUniform1i(glGetUniformLocation(program, "sphereLen"), spheres.size());
}