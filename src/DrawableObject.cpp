#include "DrawableObject.h"

int DrawableObject::nextAvailableID = 0;

DrawableObject::DrawableObject(Model *m, ShaderProgram *sp, DynamicTransform t, Material *objectMaterial, std::vector<DrawableObject*> childrenVec)
{
    model = m;
    shaderProgram = sp;
    material = objectMaterial;

    objectID = nextAvailableID;
    nextAvailableID++;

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

    objectID = nextAvailableID;
    nextAvailableID++;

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
    
    objectID = nextAvailableID;
    nextAvailableID++;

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

    objectID = nextAvailableID;
    nextAvailableID++;

    children = std::vector<DrawableObject*>();
    for(DrawableObject *child :childrenVec)
        AddChild(child);
}

DrawableObject::~DrawableObject()
{
    if(nonHeapTransformShouldDelete)
        delete this->transform;
}

void DrawableObject::AddChild(DrawableObject *child)
{
    this->transform->AddChild(child->transform);
    children.push_back(child);
}

void DrawableObject::RemoveChild(DrawableObject *child)
{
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