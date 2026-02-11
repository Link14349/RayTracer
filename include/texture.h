#ifndef __TEXTURE_H__
#define __TEXTURE_H__ 

#include "window.h"

#define TEXTURE_SIZE 1024

class Scene;
class TextureManager;

class Texture {
public:
    Texture(TextureManager* m, const char* imagePath);
    int getId() const { return id; }
private:
    int id;
    TextureManager* manager;
};

class TextureManager {
public:
    friend class Texture;
    TextureManager(Scene* s, int lc = 8) : layerCount(lc), len(0), scene(s) {
        // --- 初始化部分 ---
        glGenTextures(1, &texArray);
        glBindTexture(GL_TEXTURE_2D_ARRAY, texArray);

        // 预分配空间
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, TEXTURE_SIZE, TEXTURE_SIZE, layerCount, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

        // 设置参数（建议放在分配空间后）
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR); // 配合 Mipmap
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT); // 建议统一，除非特殊需求
        
        textures = new Texture*[layerCount];
    }
    int length() const { return len; }
    int size() const { return layerCount; }
    ~TextureManager();
    void bind();
private:
    int addTexture(Texture* text) {
        textures[len] = text;
        return len++;
    }
    int layerCount;
    int len;
    Texture** textures;
    GLuint texArray;
    Scene* scene;
};

#endif