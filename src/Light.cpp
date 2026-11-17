#include "Light.h"

Light::Light(vec3 pos, vec3 dir, LightType type, vec3 color, bool active)
{
    this->Pos = pos;
    this->Dir = dir;
    this->Color = color;
    this->Type = type;
    this->Active = active;

    this->changed = true;
}