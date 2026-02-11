#ifndef __OBJECT_H__
#define __OBJECT_H__ 

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Object {
public:
    Object(glm::vec3 pos, glm::vec3 euler = glm::vec3(0, 0, 0), float n = -1, float absorption = 1) : pos(pos), n(n), absorption(absorption), color(0, 0, 0) {}
    glm::vec3 pos;
    glm::vec3 euler;// theta, phi, psi
    glm::vec3 color;
    float n;// 折射率: -1则代表是反射
    float absorption;// 吸收率
};

class Sphere : public Object {
public:
    Sphere(glm::vec3 pos, float radius, glm::vec3 euler = glm::vec3(0, 0, 0), float n = -1, float absorption = 0) : Object(pos, euler, n, absorption), radius(radius) {}
    float radius;
    struct SphereStruct {
        // 第一组：四个标量（4*4 = 16 字节），完美对齐
        int textureId;      // 4 字节
        float radius;       // 4 字节
        float n;            // 4 字节
        float reflectivity; // 4 字节

        // 第二组：vec3 会被当作 16 字节对齐
        alignas(16) glm::vec3 pos;   // 12 字节 + 4 字节填充 (padding)
        
        // 第三组
        alignas(16) glm::vec3 euler; // 12 字节 + 4 字节填充 (padding)
        
        // 第四组
        alignas(16) glm::vec3 color; // 12 字节 + 4 字节填充 (padding)
    };
};

#endif