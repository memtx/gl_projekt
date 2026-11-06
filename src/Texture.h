#pragma once
#include "Application.h"
#include "AbstractTexture.h"

class AbstractTexture;

class Texture : public AbstractTexture
{
private:
    int width, height, channels;
    unsigned char* data;
    GLuint texID;

public:
    Texture(std::string path, GLenum activeTexture = GL_TEXTURE0);
    void bindToTextureIndex(int index);
};