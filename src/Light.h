#pragma once

#define MAX_LIGHTS 32

#include "Application.h"
#include "Transform.h"
#include "Camera.h"

class Transform;
class Camera;

typedef glm::vec3 vec3;

enum LightType :int
{
    LIGHT_POINT,
    LIGHT_DIRECTIONAL,
    LIGHT_SPOT,
};

class Light
{
public:
    bool changed;
    vec3 Pos;
    vec3 Dir;
    vec3 Color;
    LightType Type; //POINT, DIR, SPOT
    float Angle;
    bool Active;

    static Light EmptyLight() {return Light(vec3(0), vec3(0), LIGHT_POINT, vec3(1), 0, false); }
    Light(vec3 pos, vec3 dir, LightType type = LightType::LIGHT_POINT, vec3 color = vec3(1), float angle = 30, bool active = true);

    void BindToTransformable(Transform *t);
    void BindToTransformable(Camera *c);
};