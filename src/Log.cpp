#include "Log.h"

Log logger;

void Log::Info(const char *format, ...)
{
    char l_buf[ 4096 ];
    va_list l_arg;
    va_start( l_arg, format );

    vsnprintf( l_buf, sizeof( l_buf ), format, l_arg );

    va_end( l_arg );

    printf("Info: %s\n", l_buf);

}

void Log::Warn(const char *format, ...)
{
    char l_buf[ 4096 ];
    va_list l_arg;
    va_start( l_arg, format );

    vsnprintf( l_buf, sizeof( l_buf ), format, l_arg );

    va_end( l_arg );

    printf("WARNING: %s\n", l_buf);

}


void Log::FatalError(const char *format, ...)
{
    char l_buf[ 4096 ];
    va_list l_arg;
    va_start( l_arg, format );

    vsnprintf( l_buf, sizeof( l_buf ), format, l_arg );

    va_end( l_arg );

    printf("ERROR: %s\n", l_buf);

    exit(-1);
}

void Log::ResetPerFrameCounters()
{
    countVAOBinds = 0; 
    countUniforms = 0; 
    countDraws = 0;
    countOptionalUniforms = 0;
    countShaderUses = 0;
}

void Log::PrintCounters()
{
    printf("VAO:%d, Uniform:%d, Draw:%d, MaterialUniforms: %d, ShaderUses: %d\n", countVAOBinds, countUniforms, countDraws, countOptionalUniforms, countShaderUses);
}