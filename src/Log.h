#pragma once
#include <iostream>
#include <stdarg.h>

extern class Log
{
private:

public:
    void Info(const char *format, ...);
    void Warn(const char *format, ...);
    void FatalError(const char *format, ...);

    void ResetPerFrameCounters();
    void PrintCounters();

    int countVAOBinds;
    int countUniforms;
    int countDraws;
    int countOptionalUniforms;
    int countShaderUses;

} logger;