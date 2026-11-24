#pragma once
#include <algorithm>
#include "Transform.h"
#include "AbstractMove.h"

class Transform;

class LineMove : public AbstractMove
{
private:
    Transform startPos;
    Transform endPos;
    Transform move;

    Transform *t;

    glm::vec3 translateDist;

public:
    float progress;
    float step;

    LineMove(Transform *t, Transform start, Transform end, float stepSize);  
    bool Step() override; //return true on final loop (after remove)
    Transform GetCurrent(float progress = -1.0) override;


};