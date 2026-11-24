#pragma once
#include "Transform.h"

class AbstractMove
{
public:
    virtual bool Step() = 0;
    virtual Transform GetCurrent(float progress = -1.0) = 0;
    static void StepAll();

    static std::vector<AbstractMove*> moves;
};
