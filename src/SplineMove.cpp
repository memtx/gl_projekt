#include "SplineMove.h"

SplineMove::SplineMove(Transform *tr, std::vector<vec3> points, float stepSize)
{
    if(points.size() < 2)
        logger.FatalError("not enough points in bezier curve");

    moves.push_back(this);

    if(points.size() < 4)
        logger.FatalError("not enough points in spline");

    totalCurves = 1 + (points.size()-4)/3;

    t = tr;

    tr->Rotate(tr->GetRot());

    pts = std::vector<vec3>(points);

    progress = 0.0f;
    globalProgress = 0.0f;
    step = stepSize;
} 

bool SplineMove::Step()
{
    progress += step/totalCurves;
    if(progress >= 1.0)
    {
        progress = 1.0;
        this->t->ApplyMove(this);
        moves.erase(std::remove(moves.begin(), moves.end(), this), moves.end());
        delete this;
        return true;
    }
    this->t->onChange.Call(this->t);
    return false;
}



Transform SplineMove::GetCurrent(float prog) 
{    
    if(prog == -1.0)
        prog = progress;

    int bezierIndex = floor(prog*totalCurves);

    BezierMove *b;
    bool last = false;
    if(bezierIndex == totalCurves)
    {
        bezierIndex--;
        last = true;
    }
    if(bezierIndex == 0)
        b = new BezierMove(t, {pts[0],pts[1],pts[2],pts[3]}, step, true);
    else
    {   
        int idx =  3+(bezierIndex-1)*3;
        b = new BezierMove(t, {pts[3+(bezierIndex-1)*3],pts[3+(bezierIndex-1)*3+1],pts[3+(bezierIndex-1)*3+2],pts[3+(bezierIndex-1)*3+3]}, step, true);
    }
    float temp = prog;
    while(temp > 1/totalCurves)
        temp -= 1/totalCurves;

    float subInterval = temp * totalCurves;
    if(last)
        subInterval = 1.0;

    Transform result = Transform().Translate(pts[bezierIndex*3] - pts[0]+ b->Bezier(subInterval)).Scale(vec3(1,1,-1))
    .RotateWithDir(b->BezierDerivative(subInterval)*vec3(1,1,-1));
    result.RecalculateMatrix();
    
    delete b;
    return result;
}