#pragma once
#include "Application.h"

class AbstractTexture
{
public:
    virtual void bindToTextureIndex(int index) = 0;
};