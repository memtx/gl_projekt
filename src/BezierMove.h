#pragma once
#include "AbstractMove.h"
#include <algorithm>

typedef glm::vec3 vec3;

class BezierMove : public AbstractMove
{
private:
    std::vector<vec3> pts; 
    Transform *t;

public:
    float progress;
    float step;

    BezierMove(Transform *t, std::vector<vec3> points = {}, float stepSize = 0.1f, bool temporary = false);  //temporary only for easier spline counting-- blocks adding to global list
    bool Step() override; //return true on final loop (after remove)
    Transform GetCurrent(float progress = -1.0) override;

    static long Fact(int n);
    static float Bernstein(int n, int i, float t);
    vec3 Bezier(float t);
    vec3 BezierDerivative(float t);
};