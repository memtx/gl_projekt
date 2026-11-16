#include "Scene.h"



Scene::Scene()
{
    objects = std::vector<DrawableObject*>();
    skybox = nullptr;

    availableObjectIds = std::vector<int>();
    NextAvailableId = 0;
}

Scene::~Scene()
{
    for(DrawableObject *obj : objects)
        delete obj;
}

std::vector<DrawableObject*>::iterator Scene::GetIterator(DrawableObject* obj)
{
    for(auto it = objects.begin(); it != objects.end(); it++)
    {
        if(*it == obj)
            return it;
    }
    return this->objects.end();
}

/*
objects pointers are deleted with the scene!
id != -1 means it is a single object, and can use a single given ID
*/
void Scene::AddObject(DrawableObject *obj, int id)
{
    if(id == -1)
        obj->SetIdAndIncrement(&NextAvailableId);
    else
        obj->SetId(id);

    objects.push_back(obj);
}

DrawableObject* Scene::GetObject(int id)
{
    DrawableObject *obj = nullptr;
    for(int i=0; i<objects.size(); i++)
        if(objects[i]->GetID() > id)
        {
            obj = objects[i-1];
            return obj->GetChild(id);
        }
    if(objects.back()->GetID() == id)
        return objects.back();

    if(skybox->GetID() == id)
        return skybox; 

    return nullptr;
}

void Scene::DeleteObject(int id)
{
    //todo: could use binary search
    DrawableObject *obj = nullptr;
    for(int i=0; i<objects.size(); i++)
        if(objects[i]->GetID() > id)
        {
            obj = objects[i-1];
            break;
        }
    if(objects.back()->GetID() == id)
        obj = objects.back();

    if(skybox->GetID() == id)
    {
        availableObjectIds.push_back(id);
        delete skybox;
        skybox = nullptr;
        return;
    }
    if(obj == nullptr)
    {
        logger.FatalError("deleting unavailable object!");
        return;
    }

    for(int id : obj->WholeHierarchyIds())
        availableObjectIds.push_back(id);

    objects.erase(GetIterator(obj));
    delete obj;
}

void Scene::DrawSkybox()
{
    if(skybox != nullptr)
        skybox->Draw();
}

void Scene::SetSkybox(DrawableObject *sb)
{
    if(skybox)
    {
        availableObjectIds.push_back(skybox->GetID());
        delete skybox;
    }
    skybox = sb;

    skybox->SetId(GetNextAvailableId());
}

void Scene::DrawObjects()
{ 
    for(DrawableObject *obj: objects)
    { obj->Draw(); }
} 

int Scene::GetNextAvailableId()
{
    if(availableObjectIds.size() > 0)
    {
        int id = availableObjectIds.back();
        availableObjectIds.pop_back();
        return id;
    }
    else
    {
        int id = NextAvailableId;
        NextAvailableId++;
        return id;
    }
}