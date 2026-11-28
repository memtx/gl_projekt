#include "DrawableObject.h"

DrawableObject::DrawableObject(Model *m, DynamicTransform t, std::vector<DrawableObject*> childrenVec, Scene* instScene)
{
    instanceScene = instScene;
    model = m;

    objectID = -1;
    t.RecalculateMatrix(t.GetParent());

    transform = new DynamicTransform(t.trType, Transform(*t.trStart), t.trParams, t.trCountToLoop);
    //((DynamicTransform*)transform)->PostCopyInit();


    if(instanceScene != nullptr)
        instanceScene->instances[m].push_back(this->transform);

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);

    nonHeapTransformShouldDelete = true;
}

DrawableObject::DrawableObject(Model *m, DynamicTransform* t, std::vector<DrawableObject*> childrenVec, Scene* instScene)
{
    instanceScene = instScene;
    model = m;
    t->RecalculateMatrix(t->GetParent());
    transform = t;

    objectID = -1;

    if(instanceScene != nullptr)
        instanceScene->instances[m].push_back(this->transform);

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);
}

//not using pointers is fine, the transform gets deleted by the destructor (scene must be non-ptr though)
DrawableObject::DrawableObject(Model *m, Transform t, std::vector<DrawableObject*> childrenVec, Scene* instScene)
{
    instanceScene = instScene;
    model = m;
    t.RecalculateMatrix(t.GetParent());
    transform = new Transform(t);
    
    objectID = -1;

    if(instanceScene != nullptr)
        instanceScene->instances[m].push_back(this->transform);

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);

    nonHeapTransformShouldDelete = true;
}

DrawableObject::DrawableObject(Model *m, Transform* t, std::vector<DrawableObject*> childrenVec, Scene* instScene)
{
    instanceScene = instScene;
    model = m;
    t->RecalculateMatrix(t->GetParent());
    transform = t;

    objectID = -1;

    if(instanceScene != nullptr)
        instanceScene->instances[m].push_back(this->transform);

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);
}

DrawableObject::~DrawableObject()
{
    for(auto child : children)
        delete child;

    if(nonHeapTransformShouldDelete)
        delete this->transform;
}

//recursive
void DrawableObject::SetIdAndIncrement(int *id)
{
    objectID = *id;
    (*id)++;

    for(auto child : children)
        child->SetIdAndIncrement(id);
}

void DrawableObject::SetId(int id)
{
    objectID = id;
}

std::vector<int> DrawableObject::WholeHierarchyIds()
{
    std::vector<int> result = std::vector<int>();
    for(auto child : children)
    {
        for(int id : child->WholeHierarchyIds())
            result.push_back(id);
    }
    result.push_back(GetID());
    return result;
}

void DrawableObject::AddChild(DrawableObject *child)
{   
    //TODO: needs Id from scene

    this->transform->AddChild(child->transform);
    children.push_back(child);
}

void DrawableObject::RemoveChild(DrawableObject *child)
{
    //TODO: needs to return Id to scene

    for(auto i=children.begin(); i != children.end(); i++)
    {
        if(*i == child)
        {
            this->transform->RemoveChild(child->transform);
            children.erase(i);
            return;
        }
    }
    logger.FatalError("DrawableObject child to be removed not found!");
}

DrawableObject* DrawableObject::GetChild(int id)
{
    if(this->GetID() == id)
        return this;

    for(auto ch : children)
    {
        DrawableObject *child = ch->GetChild(id);
        if(child != nullptr)
            return child;
    }

    return nullptr;
}

void DrawableObject::Draw() //first draw parent, then children. I guess openGL handles the triangle draw order?
{
    if(transform->GetParent() == nullptr)
        transform->RecalculateMatrix();

    if(instanceScene != nullptr) //instances need to be drawn in a different draw call
        return;

    if(model)
    {
        if(activeShaderProgram != model->shaderProgram)
        {
            activeShaderProgram = model->shaderProgram;
            activeShaderProgram->Use();  
        }

        size_t t = time(NULL);
        activeShaderProgram->SetUnixTime(t);
        activeShaderProgram->SetTransform(transform);

        if(activeModel != model)
        {
            activeModel = model;
            activeModel->bindVAO();
            logger.countVAOBinds++;

            if(model->material)
                activeShaderProgram->ApplyMaterial(this->model->material);
        }

        for(int i=0; i<model->textures.size(); i++)
        {
            model->textures[i]->bindToTextureIndex(i);
        }
    
        logger.countDraws++;
        glStencilFunc ( GL_ALWAYS , this->GetID(), 0xFF );
        glDrawArrays(activeModel->gl_drawType,0, activeModel->dataSize);
        //případně někdy dát pro optimalizaci drawElements() //místo formátu 3 vertexů == trojúhelník, je rozdělený na indexy a vrcholy
    }

    for(DrawableObject *child : children)
        child->Draw();
    //model->unbindVAO();

}

void DrawableObject::DrawAllSceneInstances(Scene* scene)
{

    for(auto in : scene->instances)
    {
        Model* m = in.first;
        if(m != nullptr)
        {
            activeShaderProgram = m->shaderProgram;
            activeShaderProgram->Use();

            activeModel = m;
            activeModel->bindVAO();

            size_t t = time(NULL);
            activeShaderProgram->SetUnixTime(t);
            activeShaderProgram->ApplyMaterial(m->material);

            logger.countVAOBinds++;

            for(int i=0; i<m->textures.size(); i++)
            {
                m->textures[i]->bindToTextureIndex(i);
            }
        
            if(in.second.size() > 0)
            {
                glDrawArraysInstanced(m->gl_drawType, 0, m->dataSize, in.second.size());
                logger.countDraws++;
            }


        }
    }
}



 
//std::map<std::pair<Scene*,Model*>, std::vector<Transform>> DrawableObject::instanceTracker = std::map<std::pair<Scene*,Model*>, std::vector<Transform>>();
ShaderProgram* DrawableObject::activeShaderProgram = nullptr;
Model* DrawableObject::activeModel = nullptr; 