#include "LineMove.h"

LineMove::LineMove(Transform *tr, Transform start, Transform end, float moveSize)
{
    moves.push_back(this);
    t = tr;

    start.RecalculateMatrix();
    end.RecalculateMatrix();

    startPos = start;
    
    endPos = end;
    translateDist = endPos.GetPos()-startPos.GetPos();

    progress = 0.0f;
    step = moveSize;
} 

Transform LineMove::GetCurrent(float prog)
{
    if(prog == -1.0)
        prog = progress;

    Transform result = Transform().Translate(prog * translateDist).Scale(vec3(1,1,-1));
    result.RecalculateMatrix();
    return result;
}

bool LineMove::Step()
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
