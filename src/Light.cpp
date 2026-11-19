#include "Light.h"

Light::Light(vec3 pos, vec3 dir, LightType type, vec3 color, float angle, bool active)
{
    this->Pos = pos;
    this->Dir = dir;
    this->Color = color;
    this->Type = type;
    this->Active = active;
    this->Angle = angle;

    this->changed = true;
}

void Light::BindToTransform(Transform *t)
{
    t->onChange.Subscribe(
        [this](Transform *tr)
        {
            this->Pos = tr->GetPos(); 
            this->Dir = tr->GetDir();//*vec3(1,-1,1); 
            this->changed = true; 
        }
    );
}