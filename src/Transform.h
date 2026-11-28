#pragma once

#include <glm/vec3.hpp> 
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Event.h"

#define DEG2RADIAN 0.0174533f

typedef glm::vec3 vec3;
typedef glm::mat4 mat4;

class AbstractMove;

template <typename T>
class Event;

class Transform
{
private:
    vec3 pos; //only for tracking the current value 
    vec3 rot; //only for tracking the current value
    vec3 scale; //only for tracking the current value

    std::vector<AbstractMove*> activeMoves;
    std::vector<Transform*> children;
    Transform* parent = nullptr;
    mat4 mat; //holding current object's transforms
public:
    mat4 resultMat; //holding the transforms after processing with root
    //void (*onChange)(Transform *t);
    //void lambda [](Transform *trn)->void
    Event<Transform*> onChange;

    const vec3 GetPos(){ return resultMat*glm::vec4(vec3(0),1); } //so smart, instant ego boost
    const vec3 GetDir() {return vec3(resultMat[2][0],resultMat[2][1], resultMat[2][2]); }
    const vec3 GetRot()
    { 
        //return rot; 
    
        //mat = glm::transpose(mat);

        float yaw, pitch, roll;
        if (mat[0][0] == 1.0f)
        {
            yaw = atan2f(mat[2][0], mat[3][2]);
            pitch = 0;
            roll = 0;

        }else if (mat[0][0] == -1.0f)
        {
            yaw = atan2f(mat[2][0], mat[3][2]);
            pitch = 0;
            roll = 0;
        }else 
        {
            yaw = atan2(-mat[0][2],mat[0][0]);
            pitch = asin(mat[0][1]);
            roll = atan2(-mat[2][1],mat[1][1]);
        }

        //mat = glm::transpose(mat);
        vec3 result = vec3( pitch*1/DEG2RADIAN,yaw*1/DEG2RADIAN, roll*1/DEG2RADIAN);
        return result;
    }
    
    const vec3 GetScale(){ return scale; }
    //void SetPos(vec3 p) { pos=p; }; //currently don't know how, and don't have enough time to dilly-dally with QOL features
    //void SetRot(vec3 r) { rot=r; };
    //void SetScale(vec3 s){scale=s;};
    void ResetTransforms(vec3 pos = vec3(0.0f,0.0f,0.0f), vec3 rot = vec3(0.0f,0.0f,0.0f), vec3 scale = vec3(1.0f,1.0f,1.0f), mat4 mat = mat4(1));
    void ResetTransforms(Transform t);
    Transform& Rotate(vec3 r);
    Transform& Scale(vec3 s);
    Transform& Translate(vec3 t);
    Transform& RotateWithDir(vec3 pos);

    Transform& SetPos(vec3 p)
    {
        
        this->mat = mat4(   glm::vec4(mat[0][0], mat[0][1], mat[0][2],mat[0][3]),
                            glm::vec4(mat[1][0], mat[1][1], mat[1][2],mat[1][3]),
                            glm::vec4(mat[2][0], mat[2][1], mat[2][2],mat[2][3]),
                            glm::vec4(p.x, p.y, p.z,mat[3][3]));
        
       return *this;
    }

    int GetMoveCount() { return activeMoves.size(); }
    void AddMove(AbstractMove* mv);
    void ApplyMove(AbstractMove* mv);
    Transform GetMoveDestination();

    void AddChild(Transform* child);
    void RemoveChild(Transform* child);
    int GetChildrenCount() { return children.size(); }
    Transform* GetParent() { return parent; }

    bool IsEqualTo(Transform t)
    {
        return this->pos == t.pos && this->rot == t.rot && this->scale == t.scale;
    }

    Transform(glm::vec3 pos = vec3(0.0f,0.0f,0.0f), vec3 rot = vec3(0.0f,0.0f,0.0f), vec3 scale = vec3(1.0f,1.0f,1.0f), mat4 mat = mat4(1));

    void RecalculateMatrix(Transform* t = nullptr);
};