#include "Light.h"

Light::Light(vec3 pos, vec3 dir, LightType type, vec3 color, vec3 attenuation, float angle, bool active)
{
    this->Pos = pos;
    this->Dir = dir;
    this->Color = color;
    this->Type = type;
    this->Active = active;
    this->Angle = angle;
    this->Attenuation = attenuation;

    this->changed = true;
}

void Light::BindToTransformable(Transform *t)
{
    t->onChange.Subscribe(
        [this](Transform *tr)
        {
            this->Pos = tr->GetPos(); 
            this->Dir = tr->GetDir();//*vec3(1,-1,1); 
            this->changed = true; 
        }
    );
    t->onChange.Call(t);
}

void Light::BindToTransformable(Camera *c)
{
    c->viewUpdate->Subscribe(
        [this](Camera *cam)
        {
            this->Pos = cam->GetPos(); 
            this->Dir = cam->GetDir();//*vec3(1,-1,1); 
            this->changed = true; 
        }
    );
    c->viewUpdate->Call(c);
}