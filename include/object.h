#ifndef __OBJECT_H__
#define __OBJECT_H__ 

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "texture.h"

glm::mat3 eulerMat3Inv(glm::vec3 euler);

class Object {
public:
    Object(glm::vec3 pos, glm::vec3 e = glm::vec3(0, 0, 0), float n = -1, float absorption = 1) : pos(pos), euler(e), n(n), absorption(absorption), color(0, 0, 0), texture(nullptr) {}
    void bindTexture(Texture* tex) {
        texture = tex;
    }
    glm::vec3 pos;
    glm::vec3 euler;// theta, phi, psi
    glm::vec3 color;
    float n;// 折射率: -1则代表是反射
    float absorption;// 吸收率
// private:
    Texture* texture;
};

class Sphere : public Object {
public:
    Sphere(glm::vec3 pos, float radius, glm::vec3 e = glm::vec3(0, 0, 0), float n = -1, float absorption = 0) : Object(pos, e, n, absorption), radius(radius) {}
    float radius;
    struct SphereStruct {
        // 第一组：四个标量（4*4 = 16 字节），完美对齐
        int textureId;      // 4 字节
        float radius;       // 4 字节
        float n;            // 4 字节
        float reflectivity; // 4 字节

        // 第二组：vec3 会被当作 16 字节对齐
        alignas(16) glm::vec3 pos;   // 12 字节 + 4 字节填充 (padding)
        alignas(16) glm::vec3 color; // 12 字节 + 4 字节填充 (padding)
        alignas(16) glm::vec3 t1; // 12 字节 + 4 字节填充 (padding)
        alignas(16) glm::vec3 t2; // 12 字节 + 4 字节填充 (padding)
        alignas(16) glm::vec3 t3; // 12 字节 + 4 字节填充 (padding)
    };
    static_assert(sizeof(SphereStruct) == 96, "Sphere struct size must be 64 bytes for TBO alignment!");
    SphereStruct toStruct() const {
        SphereStruct s;
        s.textureId = -1;
        if (texture != nullptr) {
            s.textureId = texture->getId();
        }
        s.radius = radius;
        s.n = n;
        s.reflectivity = 1 - absorption;
        s.pos = pos;
        s.color = color;
        glm::mat3 m = eulerMat3Inv(euler);
        s.t1 = m[0];
        s.t2 = m[1];
        s.t3 = m[2];
        return s;
    }
};

#endif