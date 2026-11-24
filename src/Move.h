#pragma once
#include <algorithm>
#include "Transform.h"


class Transform;

class Move
{
private:
    Transform startPos;
    Transform endPos;
    Transform move;

    Transform *t;

    glm::vec3 translateDist;

    static std::vector<Move*> moves;

public:
    float progress;
    float step;

    Move(Transform *t, Transform start, Transform end, float stepSize);  
    bool Step(); //return true on final loop (after remove)
    static void StepAll();
    Transform GetCurrent(float progress = -1.0);


};