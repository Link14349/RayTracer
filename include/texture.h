#ifndef __TEXTURE_H__
#define __TEXTURE_H__ 

#include "window.h"

#define TEXTURE_SIZE 1024

class TextureManager;

class Texture {
public:
    Texture(TextureManager* m, const char* imagePath);
private:
    int id;
    TextureManager* manager;
};

class TextureManager {
public:
    friend class Texture;
    TextureManager(int lc = 8) : layerCount(lc), len(0) {
        glGenTextures(1, &texArray);
        glBindTexture(GL_TEXTURE_2D_ARRAY, texArray);

        // 设置过滤参数
        // 缩放设置
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        // 环绕设置
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        // 预分配存储空间
        glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA8, TEXTURE_SIZE, TEXTURE_SIZE, layerCount, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
        textures = new Texture*[layerCount];
    }
    int length() const { return len; }
    int size() const { return layerCount; }
    ~TextureManager();
private:
    int addTexture(Texture* text) {
        textures[len] = text;
        return len++;
    }
    int layerCount;
    int len;
    Texture** textures;
    GLuint texArray;
};

#endif