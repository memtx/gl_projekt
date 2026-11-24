#pragma once
#include "Transform.h"
#include "LineMove.h"
#include "Log.h"

class LineMove;

enum DynTransformType
{
    DT_LINEAR_ROTATE,
    DT_LINEAR_WANDER,
};

class DynamicTransform :public Transform
{
private:
    static std::vector<DynamicTransform*> transforms; //used for updating
    int trCurrentCount;
public:
    DynTransformType trType;
    Transform *trStart;
    vec3 trParams;
    float trCountToLoop;

    /*
    L_ROTATE - increment
    L_WANDER - ranges (counttoloop does nothing)
    */
    DynamicTransform(DynTransformType DT_TYPE, Transform trStart, vec3 params, float trCountToLoop);
    void PostCopyInit(); //copy constructor doesn't work for my use case
    ~DynamicTransform();
    static void UpdateDynamicTransforms(float deltaTime);
    
};