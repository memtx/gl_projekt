#pragma once

#define MAX_LIGHTS 32

#include "Application.h"


typedef glm::vec3 vec3;

enum LightType :int
{
    LIGHT_POINT,
    LIGHT_DIRECTIONAL,
    LIGHT_SPOT,
};

class Light
{
private:

public:
    bool changed;
    vec3 Pos;
    vec3 Dir;
    vec3 Color;
    LightType Type; //POINT, DIR, SPOT
    bool Active;

    Light(vec3 pos, vec3 dir, LightType type = LightType::LIGHT_POINT, vec3 color = vec3(1), bool active = true);
};