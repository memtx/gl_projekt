#pragma once
#include "vector"

#include "DrawableObject.h"
#include "ShaderProgram.h"
#include "Light.h"
#include "Model.h"

class ShaderProgram;
class DrawableObject;
class CubeMap;
class Light;
class Model;

class Scene
{
private:
    std::vector<DrawableObject*> objects;
    std::vector<Light*> lights;
    DrawableObject *skybox;


    std::vector<int> availableObjectIds;
    int NextAvailableId;

    std::vector<Scene*>::iterator GetIterator(Scene* child);
    std::vector<DrawableObject*>::iterator GetIterator(DrawableObject* obj);
    
public:
    std::map<Model*, std::vector<Transform*>> instances;
    std::map<Model*, int> instanceIds;

    Scene();
    ~Scene();
    void AddObject(DrawableObject *obj, int id = -1);
    void DeleteObject(int id);
    void AddLight(Light* light);
    void DeleteLight(Light* light);
    void UnloadLights(std::vector<ShaderProgram*> sps);
    void LoadLights(std::vector<ShaderProgram*> sps);
    void UpdateLights(std::vector<ShaderProgram*> sps);

    DrawableObject* GetObject(int id);
    void DrawSkybox();
    void SetSkybox(DrawableObject* skybox);
    void DrawObjects();

    int GetNextAvailableId();
};