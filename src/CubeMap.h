#pragma once
#include "Application.h"
#include "AbstractTexture.h"

class AbstractTexture;

class CubeMap : public AbstractTexture
{
private:
    int width, height, channels;
    GLuint texID;
public:
    CubeMap(std::string posX, std::string negX, std::string posY, std::string negY, std::string posZ, std::string negZ);
    void bindToTextureIndex(int index);
};