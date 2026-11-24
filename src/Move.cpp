#include "Move.h"

std::vector<Move*> Move::moves = std::vector<Move*>();

Move::Move(Transform *tr, Transform start, Transform end, float moveSize)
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

Transform Move::GetCurrent(float prog)
{
    if(prog == -1.0)
        prog = progress;

    // "babe, why is the scale multiplied by -1 on the Z axis?"
    //// "Don't worry about it babe ('v')"
    // "ok <3"
    // "yay <3"
    Transform result = Transform().Translate(prog * translateDist).Scale(vec3(1,1,-1));
    result.RecalculateMatrix();
    return result;
}

bool Move::Step()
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

void Move::StepAll()
{
    //for(auto move : moves)
    //    move->Step();
    std::vector<Move*> movecpy(Move::moves);
    
    for(int i=0; i<movecpy.size(); i++)
        if(movecpy[i]->Step())
            {} 
}