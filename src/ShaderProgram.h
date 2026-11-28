#pragma once

#include <stdarg.h>
#include <vector>
#include <functional>

#include "Light.h"
#include "Shader.h"
#include "Transform.h"
#include "Camera.h"
#include "Event.h"
#include "Material.h"
#include "MaterialProperty.h"
#include "Model.h"

#define MAX_INSTANCES 128

class Shader;
class Transform;
class Camera;
template <typename T>
class Event;
class logger;
class Material;
struct MaterialProperty;
enum MatDatTypes : unsigned int;
class Light;
class Model;

struct LightLoc
{
    GLint PosLoc; //vec3
    GLint DirLoc; //vec3
    GLint ColorLoc; //vec3
    GLint AttenuationLoc; //vec3
    GLint TypeLoc; //int : POINT, DIR, SPOT
    GLint AngleLoc; //float
    GLint ActiveLoc; //bool
};

using namespace std::placeholders;
class ShaderProgram
{
private:
    GLint GetVarLocation(const char* name);
    void SetFloat(GLint location, float value);
    float GetFloat(GLint location);
    void SetInt(GLint location, int value);
    int  GetInt(GLint location);
    void SetBool(GLint location, bool value);
    bool  GetBool(GLint location);
    void SetVec3(GLint location, vec3 value);
    vec3 GetVec3(GLint location);

    void OnUpdateProjection(Camera *c);
    void OnUpdateView(Camera *c);

    GLint modelMatLoc;
    GLint viewMatLoc;
    GLint projMatLoc;
    GLint unixSecsLoc;

    std::vector<LightLoc> lightLocs;

    GLint cameraPosLoc;

    Camera *camera;
    mat4 cameraView;
    mat4 cameraProj;

    static ShaderProgram *lastUsedShaderProgram;
    Material *lastUsedMaterial;

    std::vector<Light> lightCache;
    

    GLuint id;

public:
    ShaderProgram(Camera *camera = nullptr, int shaderCount = 0, ...); //Create and link the shader program 
    void Use();
    static void Disuse();
    void AddShader();
    void RemoveShader();
    bool HasTransform() { return this->modelMatLoc != -1; }
    void SetTransform(Transform *t);
    void SetInstanceTransforms(std::vector<Transform*> trs, Model *m);
    void SetUnixTime(int time);
    MaterialProperty GetMaterialProperty(std::string name, MatDatTypes matType);
    void ApplyMaterial(Material *material);

    void SetAmbientStrength(float normalizedStrength);
    void SetLight(Light *ld, int index);
    bool HasLights(int index = 0) { return this->lightLocs[index].TypeLoc != -1; }


    void UseCamera(Camera *c);

};