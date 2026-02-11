#ifndef __SCENE_H__
#define __SCENE_H__ 

#include "window.h"
#include "camera.h"
#include "texture.h"
#include "object.h"

class Scene {
    friend class Window;
    friend class TextureManager;
public:
    Scene(int lc = 8) : manager(this, lc) { }
    void setup();
    // Scene(TextureManager* m) : manager(m) {}
    void addSphere(Sphere* s) {
        spheres.push_back(s);
    }

    void bindCamera(Camera* cam) {
        camera = cam;
    }

    Texture* addTexture(const char* path) {
        return new Texture(&manager, path);
    }
private:
    void bindTBO();
    Camera* camera;
    std::vector<Sphere*> spheres;
    TextureManager manager;// 管理纹路
    unsigned int program;
    GLuint tboBuffer, tboTexture;
};

#endif