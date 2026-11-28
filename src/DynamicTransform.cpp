#include "DynamicTransform.h"

void DynamicTransform::UpdateDynamicTransforms(float deltaTime)
{
    for(DynamicTransform* tr : DynamicTransform::transforms)
    {
        switch(tr->trType)
        {
            case DT_LINEAR_ROTATE:
            {
                tr->Rotate(tr->trParams);
                tr->trCurrentCount++;
                if(tr->trCurrentCount > tr->trCountToLoop)
                { 
                    tr->ResetTransforms(*tr);
                    tr->trCurrentCount = 0;
                }
                break;
            }
            case DT_LINEAR_WANDER:
            {
                
                if(tr->GetMoveCount() == 0)
                {
                    int x = static_cast<int>(round(tr->trParams.x));
                    int y = static_cast<int>(round(tr->trParams.y));
                    int z = static_cast<int>(round(tr->trParams.z));

                    tr->trStart->Translate(vec3(0));
                    Transform nextPos = Transform(vec3(tr->trStart->GetPos()+vec3(rand()%(2*x)-x, rand()%(2*y)-y, rand()%(2*z)-z)));
                    tr->AddMove(new LineMove(tr,tr->GetPos(), nextPos, tr->trCountToLoop));
                }
                
            }


        }
    }
}

std::vector<DynamicTransform*> DynamicTransform::transforms = std::vector<DynamicTransform*>();

DynamicTransform::DynamicTransform(DynTransformType DT_TYPE, Transform beginTransform, vec3 increment, float incrementCount)
{

    
    this->trType = DT_TYPE;
    beginTransform.RecalculateMatrix();
    this->trStart = new Transform(beginTransform);

    this->ResetTransforms(*trStart);

    this->RecalculateMatrix(this->GetParent());
    this->trParams = increment;

    this->trCountToLoop = incrementCount;
    this->trCurrentCount = 0;

    transforms.push_back(this);
}

void DynamicTransform::PostCopyInit()
{
    DynamicTransform::transforms.push_back(this);
}

DynamicTransform::~DynamicTransform()
{
    delete this->trStart;

    for(auto i=transforms.begin(); i!=transforms.end(); i++)
    {
        if(*i == this)
        {
            transforms.erase(i);
            return;
        }
    }
    //logger.FatalError("Couldn't remove DynamicTransform from list!");
    logger.Warn("Couldn't remove DynamicTransform from list! (did you accidentally destroy it outside?)");

}

