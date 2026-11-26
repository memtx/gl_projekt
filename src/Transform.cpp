#include "Transform.h"
#include "ShaderProgram.h"
#include "AbstractMove.h"


Transform::Transform(vec3 t, vec3 r, vec3 s, mat4 m)
{
    /*
    this->rot = r;
    this->pos = t;
    this->scale = s;
    */
    this->rot = vec3(0);
    this->pos = vec3(0);
    this->scale = vec3(1);
    
    mat = mat4(1);

    onChange = Event<Transform*>();

    this->Translate(t);
    this->Rotate(r);
    this->Scale(s*vec3(1,1,-1)); // fixes bullshit with models flipping on the Z-axis

    if(m != mat4(1))
        mat = m;

    activeMoves = std::vector<AbstractMove*>();
    children = std::vector<Transform*>();
}

void Transform::AddChild(Transform *child)
{
    children.push_back(child);
    child->parent = this;
}

void Transform::RemoveChild(Transform *child)
{
    for(auto i=children.begin(); i != children.end(); i++)
    {
        if(*i == child)
        {
            children.erase(i);
            child->parent = nullptr;
            return;
        }
    }
    logger.FatalError("DrawableObject child to be removed not found!");
}

void Transform::RecalculateMatrix(Transform *t)
{
    if(t != nullptr)
    {
        resultMat = t->resultMat * mat;
        this->rot += t->rot;
        this->pos += t->pos;
        this->scale *= t->scale;
    }
    else
    {
        resultMat = mat;   

        for(int i=activeMoves.size()-1; i>=0; i--)
        {

            Transform c = activeMoves[i]->GetCurrent();
            
            resultMat = resultMat * c.mat;
            
            this->rot += c.rot;
            this->pos += c.pos;
            this->scale *= c.scale;
        }
    }

    for(Transform* child : children)
        child->RecalculateMatrix(this);
}

Transform Transform::GetMoveDestination()
{
    Transform t = Transform(*this);
    for(int i=activeMoves.size()-1; i>=0; i--)
    {
        t.Translate(activeMoves[i]->GetCurrent(1).GetPos());
    }
    return t;
}

void Transform::AddMove(AbstractMove * mv)
{
    this->activeMoves.push_back(mv);
}

void Transform::ApplyMove(AbstractMove *mv)
{
    Transform current = mv->GetCurrent();
    
    this->Translate(current.GetPos())
    //.RotateWithDir(current.GetDir()).Scale(current.GetScale());
    //this->RotateWithDir(current.GetDir());
    .Rotate(current.GetRot());

    activeMoves.erase(std::remove(activeMoves.begin(), activeMoves.end(), mv), activeMoves.end());   
}

void Transform::ResetTransforms(vec3 t, vec3 r, vec3 s, mat4 m)
{
    this->rot = vec3(0);
    this->pos = vec3(0);
    this->scale = vec3(1);
    
    mat = mat4(1);

    this->Translate(t);
    this->Rotate(r);
    this->Scale(s*vec3(1,1,-1));

    if(m != mat4(1))
        mat = m;
        
    onChange.Call(this);
}

void Transform::ResetTransforms(Transform t)
{
    this->rot = vec3(0);
    this->pos = vec3(0);
    this->scale = vec3(1);
    
    mat = mat4(1);

    this->Translate(t.GetPos());
    this->Rotate(t.GetRot());
    this->Scale(t.GetScale());

    if(t.mat != mat4(1))
        mat = t.mat;

    onChange.Call(this);
}

Transform& Transform::Rotate(vec3 r) //Ideálně rotovat po osách zvlášť. Pro transformace At -> S1 -> R1 -> T1 -> R2  zapíšeme matematicky jako An = R2 T1 R1 S1 At (nebo naopak ale transponované)
{
    this->rot += r;

    mat = glm::rotate(mat, r.x*DEG2RADIAN, glm::vec3(1.0f,0.0f,0.0f));
    mat = glm::rotate(mat, r.y*DEG2RADIAN, glm::vec3(0.0f,1.0f,0.0f));
    mat = glm::rotate(mat, r.z*DEG2RADIAN, glm::vec3(0.0f,0.0f,1.0f));

    onChange.Call(this);
    for(Transform *child : children)
        child->Rotate(vec3(0));

    return *this;
}

Transform& Transform::Scale(vec3 s)
{ 
    this->scale *= s; 
    mat = glm::scale(mat, s); 

    onChange.Call(this);

   return *this;
}

Transform& Transform::Translate(vec3 t)
{ 
    this->pos += t; 
    mat = glm::translate(mat, t); 

    onChange.Call(this);

    return *this;
}

Transform& Transform::RotateWithDir( vec3 dir)
{
    /*
    vec2 dx = glm::normalize(vec2(dir.y, dir.z));
    vec2 dy = glm::normalize(vec2(dir.x, dir.z));

    vec2 px = glm::normalize(vec2(0, 1));
    vec2 py = glm::normalize(vec2(0, 1));

    float rx = acos(glm::dot(dx, px));
    float ry = acos(glm::dot(dy, py));

    this->Rotate(vec3(rx*180, ry*180, 0));
    */
    dir = glm::normalize(vec3(dir.x, 0, dir.z));

    mat *= glm::inverse(glm::lookAt(vec3(0), dir*vec3(1,1,1), vec3(0,1,0)));
    
    onChange.Call(this);
    return *this;
}