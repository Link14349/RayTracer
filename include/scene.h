#ifndef __SCENE_H__
#define __SCENE_H__ 

#include "camera.h"
#include "texture.h"
#include "object.h"

class Scene {
    friend class Window;
public:
    Scene(int lc = 8) : manager(lc) {}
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
    Camera* camera;
    std::vector<Sphere*> spheres;
    TextureManager manager;// 管理纹路
};

#endif