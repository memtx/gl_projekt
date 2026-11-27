#include "BezierMove.h"
#include "math.h"

BezierMove::BezierMove(Transform *tr, std::vector<vec3> points, float stepSize, bool temporary)
{
    if(points.size() < 2)
        logger.FatalError("not enough points in bezier curve");
    
    if(temporary == false) 
    {
        moves.push_back(this);
        t = tr;

        tr->Rotate(tr->GetRot());
    }
    pts = std::vector<vec3>(points);

    progress = 0.0f;
    step = stepSize;
} 

bool BezierMove::Step()
{
    progress += step;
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

Transform BezierMove::GetCurrent(float prog) 
{    
    if(prog == -1.0)
        prog = progress;

    Transform result = Transform().Translate(Bezier(prog)).Scale(vec3(1,1,-1))
    //.RotateWithDir(pts[3]*vec3(2,2,-2));
    .RotateWithDir(BezierDerivative(prog)*vec3(1,1,-1));
    result.RecalculateMatrix();
    return result;
}

long BezierMove::Fact(int n)
{
    long f = 1;
    for (int i=1; i<=n; ++i)
        f *= i;
    return f;
}

float BezierMove::Bernstein(int n, int i, float t)
{
    //return (i%n == 0 ? 1 : n) * pow(t, i) * pow(1-t, n-i); 

    return (Fact(n) / (Fact(i)*Fact(n-i))) * pow(t, i) * pow(1-t, n-i);
    
    /*if(n == 3)
    {
        switch(i)
        {
            case 0:
                return pow(1-t, 3);
            case 1:
                return 3*t
        }
    }
    else
    logger.FatalError("bad n");*/
}

vec3 BezierMove::Bezier(float t)
{
    const int n = pts.size()-1;

    std::vector<vec3> actualPts = std::vector<vec3>(); //remove start so it begins on zero
    for(auto pt : pts)
        actualPts.push_back(pt-pts[0]);

    vec3 result = vec3(0);
    for(int i=0; i<=n; i++) // první je vec3(0), bude vždy 0
    {
        float b = Bernstein(n, i, t);
        result += actualPts[i]*b;
    }

    return result;
}

vec3 BezierMove::BezierDerivative(float t)
{
    const int n = pts.size()-1;

    std::vector<vec3> actualPts = std::vector<vec3>(); //remove start so it begins on zero
    for(auto pt : pts)
        actualPts.push_back(pt-pts[0]);

    vec3 result = vec3(0);
    for(int i=0; i<=n-1; i++) // první je vec3(0), bude vždy 0
    {
        result += Bernstein(n-1,i,t) * (actualPts[i+1]-actualPts[i]);
    }
    return result;
}