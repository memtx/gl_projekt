#include "LineMove.h"

LineMove::LineMove(Transform *tr, Transform start, Transform end, float moveSize)
{
    moves.push_back(this);
    t = tr;

    tr->Rotate(tr->GetRot());

    start.RecalculateMatrix();
    end.RecalculateMatrix();

    endPos = Transform(vec3(0), vec3(0), vec3(1,1,-1)).Translate(end.GetPos()-start.GetPos()).Rotate(vec3(0)).Scale(vec3(1,1,-1) );
    endPos.RecalculateMatrix();


    progress = 0.0f;
    step = moveSize;
} 

Transform LineMove::GetCurrent(float prog)
{
    if(prog == -1.0)
        prog = progress;

    Transform result = Transform().Translate(endPos.GetPos() * prog).Scale(vec3(1,1,-1))
    //.Rotate(vec3(0,90, 0));
    .RotateWithDir( endPos.GetPos()*vec3(2,2,-2));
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
    ;   this->t->onChange.Call(this->t);
        moves.erase(std::remove(moves.begin(), moves.end(), this), moves.end());
        delete this;
        return true;
    }
    this->t->onChange.Call(this->t);
    return false;
}
