#include "AbstractMove.h"

std::vector<AbstractMove*> AbstractMove::moves = std::vector<AbstractMove*>();

void AbstractMove::StepAll()
{
    //for(auto move : moves)
    //    move->Step();
    std::vector<AbstractMove*> movecpy(AbstractMove::moves);
    
    for(int i=0; i<movecpy.size(); i++)
        if(movecpy[i]->Step())
            {} 
}