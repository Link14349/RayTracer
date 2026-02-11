#include "texture.h"
#include "scene.h"
#include "stb_image_resize2.h"

Texture::Texture(TextureManager* m, const char* imagePath) : manager(m), id(m->addTexture(this)) {
    glActiveTexture(GL_TEXTURE0);
    int w, h, n;
    unsigned char* data = stbi_load(imagePath, &w, &h, &n, 4);
    unsigned char* resizedData = (unsigned char*)malloc(TEXTURE_SIZE * TEXTURE_SIZE * 4);

    // 执行缩放
    stbir_resize_uint8_linear(data, w, h, 0, 
                            resizedData, TEXTURE_SIZE, TEXTURE_SIZE, 0, 
                            STBIR_RGBA);
    
    glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, id, TEXTURE_SIZE, TEXTURE_SIZE, 1, GL_RGBA, GL_UNSIGNED_BYTE, resizedData);
    glGenerateMipmap(GL_TEXTURE_2D_ARRAY); // 必须匹配你的绑定目标
    free(resizedData);
    stbi_image_free(data);
}

TextureManager::~TextureManager() {
    for (int i = 0; i < len; i++)
        delete textures[i];
    glDeleteTextures(1, &texArray);
}

void TextureManager::bind() {
    glUseProgram(scene->program);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_ARRAY, texArray);
    glUniform1i(glGetUniformLocation(scene->program, "u_textures"), 0);
}