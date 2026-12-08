#include "Scene.h"



Scene::Scene()
{
    objects = std::vector<DrawableObject*>();
    lights = std::vector<Light*>();
    instances = std::map<Model*, std::vector<Transform*>>();
    instanceIds = std::map<Model*, int>();
    skybox = nullptr;

    availableObjectIds = std::vector<int>();
    NextAvailableId = 0;
}

Scene::~Scene()
{
    for(DrawableObject *obj : objects)
        delete obj;

    for(Light *light : lights)
        delete light;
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
    auto test = objects.back();
    if(objects.back()->GetID() == id)
        obj = objects.back();

    for(auto ins : instanceIds)
    {
        if(ins.second == id)
        {
            for(auto in : instances[ins.first])
            {
                //objects.erase(std::find(objects.begin(), objects.back(), in))
                auto obc = std::vector<DrawableObject*>(objects);
                for(auto ob : obc)
                {
                    if(ob->transform == in)
                    {
                        objects.erase(std::find(objects.begin(), objects.end(), ob));
                        break;
                    }
                }
                delete in;
            }
            instances.erase(ins.first);
            instanceIds.erase(ins.first);
            return;
        }
    }

    if(skybox != nullptr && skybox->GetID() == id)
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

void Scene::AddLight(Light* light)
{
    if(lights.size() < MAX_LIGHTS)
        lights.push_back(light);
    else
        logger.FatalError("tried to add a light to scene past the light limit");
}

void Scene::DeleteLight(Light* light)
{
    lights.erase(std::find(lights.begin(), lights.end(), light));
}

void Scene::UpdateLights(std::vector<ShaderProgram*> sps)
{
    
    for(int i=0; i<lights.size(); i++)
    {
        for(auto sp : sps)
            if(lights[i]->changed && sp->HasLights())
                sp->SetLight(lights[i], i);
        lights[i]->changed = false;
    }   
}

void Scene::LoadLights(std::vector<ShaderProgram*> sps)
{
	for(auto sp : sps)
		for(int i = 0; i<lights.size(); i++)
			sp->SetLight(lights[i], i);
}

void Scene::UnloadLights(std::vector<ShaderProgram*> sps)
{
    Light offLight = Light::EmptyLight();
    for(auto sp : sps)
        for(int i=0; i<MAX_LIGHTS; i++)
            sp->SetLight(&offLight, i);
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

    DrawableObject::DrawAllSceneInstances(this);
} 

int Scene::GetNextAvailableId()
{
    if(availableObjectIds.size() > 0)
    {
        std::vector<int>::iterator smallest = availableObjectIds.begin();
        for(std::vector<int>::iterator id = availableObjectIds.begin(); id != availableObjectIds.end(); id++)
            smallest = (*id) < (*smallest) ? id : smallest;

        int result = (*smallest);
        availableObjectIds.erase(smallest);
        return result;
    }
    else
    {
        int id = NextAvailableId;
        NextAvailableId++;
        return id;
    }
}