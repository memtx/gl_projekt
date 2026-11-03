#pragma once
#include "Application.h"

class Texture
{
private:
    int width, height, channels;
    unsigned char* data;
    GLuint texID;

public:
    Texture(std::string path);
};