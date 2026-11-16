#include "DrawableObject.h"

DrawableObject::DrawableObject(Model *m, ShaderProgram *sp, DynamicTransform t, Material *objectMaterial, std::vector<DrawableObject*> childrenVec)
{
    model = m;
    shaderProgram = sp;
    material = objectMaterial;

    objectID = -1;

    //t.RecalculateMatrix();
    transform = new DynamicTransform(t);
    ((DynamicTransform*)transform)->PostCopyInit();

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);

    nonHeapTransformShouldDelete = true;
}

DrawableObject::DrawableObject(Model *m, ShaderProgram *sp, DynamicTransform* t, Material *objectMaterial, std::vector<DrawableObject*> childrenVec)
{
    model = m;
    shaderProgram = sp;
    transform = t;
    material = objectMaterial;

    objectID = -1;

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);
}


//not using pointers is fine, the transform gets deleted by the destructor (scene must be non-ptr though)
DrawableObject::DrawableObject(Model *m, ShaderProgram *sp, Transform t, Material *objectMaterial, std::vector<DrawableObject*> childrenVec)
{
    model = m;
    shaderProgram = sp;
    material = objectMaterial;
    
    objectID = -1;

    t.RecalculateMatrix();
    transform = new Transform(t);

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);

    nonHeapTransformShouldDelete = true;
}

DrawableObject::DrawableObject(Model *m, ShaderProgram *sp, Transform* t, Material *objectMaterial, std::vector<DrawableObject*> childrenVec)
{
    model = m;
    shaderProgram = sp;
    transform = t;
    material = objectMaterial;

    objectID = -1;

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
    if(activeShaderProgram != shaderProgram)
    {
        activeShaderProgram = shaderProgram;
        activeShaderProgram->Use();  
    }

    size_t t = time(NULL);
    shaderProgram->SetUnixTime(t);
    shaderProgram->SetTransform(transform);
    
    if(this->material != nullptr)
    {
        activeShaderProgram->ApplyMaterial(this->material);
    }
    

    if(activeModel != model && model)
    {
        activeModel = model;
        activeModel->bindVAO();
        logger.countVAOBinds++;
    }

    if(model)
    {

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

void DrawableObject::ClearActiveShader()
{
    activeShaderProgram = nullptr;
}
 
ShaderProgram* DrawableObject::activeShaderProgram = nullptr;
Model* DrawableObject::activeModel = nullptr; 