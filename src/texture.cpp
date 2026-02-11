#include "texture.h"

Texture::Texture(TextureManager* m, const char* imagePath) : manager(m), id(m->addTexture(this)) {
    int w, h, n;
    unsigned char* data = stbi_load(imagePath, &w, &h, &n, 4);
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, id, TEXTURE_SIZE, TEXTURE_SIZE, 1, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);
}

TextureManager::~TextureManager() {
    for (int i = 0; i < len; i++)
        delete textures[i];
    glDeleteTextures(1, &texArray);
}