#pragma once
#include "vector"

#include "DrawableObject.h"

class DrawableObject;
class CubeMap;


class Scene
{
private:
    std::vector<DrawableObject*> objects;
    DrawableObject *skybox;

    std::vector<int> availableObjectIds;
    int NextAvailableId;

    std::vector<Scene*>::iterator GetIterator(Scene* child);
    std::vector<DrawableObject*>::iterator GetIterator(DrawableObject* obj);
    
public:
    Scene();
    ~Scene();
    void AddObject(DrawableObject *obj, int id = -1);
    void DeleteObject(int id);
    DrawableObject* GetObject(int id);
    void DrawSkybox();
    void SetSkybox(DrawableObject* skybox);
    void DrawObjects();

    int GetNextAvailableId();
};