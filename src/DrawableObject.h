#pragma once

#include "Model.h"
#include "Transform.h"
#include "ShaderProgram.h"
#include "Material.h"
#include "AbstractTexture.h"
#include "Scene.h"

class AbstractTexture;
class ShaderProgram;
class Model;
class Transform;
class Material;
class Scene;

class DrawableObject
{
private:
    bool nonHeapTransformShouldDelete = false;
    static Model* activeModel;
    static ShaderProgram* activeShaderProgram;
    int objectID;

    std::vector<DrawableObject*> children;

    static std::map<std::pair<Scene*,Model*>, std::vector<Transform>> instanceTracker;
public:
    Model *model;
    Transform *transform;
    Scene* instanceScene;

    DrawableObject(Model *model, DynamicTransform dynTransform,  std::vector<DrawableObject*> children = std::vector<DrawableObject*>(), Scene* instanceScene = nullptr);
    DrawableObject(Model *model, DynamicTransform* dynTransform, std::vector<DrawableObject*> children = std::vector<DrawableObject*>(), Scene* instanceScene = nullptr);
    DrawableObject(Model *model, Transform *transform = nullptr, std::vector<DrawableObject*> children = std::vector<DrawableObject*>(), Scene* instanceScene = nullptr);
    DrawableObject(Model *model, Transform transform = Transform(), std::vector<DrawableObject*> children = std::vector<DrawableObject*>(), Scene* instanceScene = nullptr);

    void AddChild(DrawableObject *child);
    void RemoveChild(DrawableObject *child);
    DrawableObject* GetChild(int id);
    int GetChildrenCount() { return children.size(); };
    int GetID() {return objectID; }
    static void ClearActiveShader() { activeShaderProgram = nullptr; }
    static void ClearInstanceTracker() { instanceTracker.clear(); }

    std::vector<int> WholeHierarchyIds();
    void SetIdAndIncrement(int *id);
    void SetId(int id);

    ~DrawableObject();
    void Draw();
    static void DrawAllSceneInstances(Scene* scene);
};