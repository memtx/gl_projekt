#pragma once
#include "BezierMove.h"

class SplineMove : public AbstractMove
{
private:
    std::vector<vec3> pts; 

    Transform *t;

public:
    float globalProgress;
    float progress;
    float step;

    float totalCurves;

    SplineMove(Transform *t, std::vector<vec3> points = {}, float stepSize = 0.1f);  
    bool Step() override; //return true on final loop (after remove)
    Transform GetCurrent(float progress = -1.0) override;

    static float remap(float x, glm::vec2 from, glm::vec2 to)
    {
        return to.x + (to.y - to.x)/(from.y-from.x) * (x - from.x);
    }
};