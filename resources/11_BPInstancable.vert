#version 330 core

uniform mat4 modelMatrix = mat4(1.0f);
uniform mat4 viewMatrix = mat4(1.0f);
uniform mat4 projectionMatrix = mat4(1.0f);

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uvPos;

layout (location = 4) in vec4 m0;
layout (location = 5) in vec4 m1;
layout (location = 6) in vec4 m2;
layout (location = 7) in vec4 m3;

out vec3 fragNormal;
out vec3 fragPos;
out vec2 texCoord;

void main()
{
    mat4 usedModelMat;
    if(gl_InstanceID > 0 || modelMatrix == mat4(-1))
        usedModelMat = mat4(m0,m1,m2,m3);
    else
        usedModelMat = modelMatrix;

    gl_Position = projectionMatrix * viewMatrix * usedModelMat * vec4(position, 1);
    
    
    //float shade = 0.3 + 0.7 * abs(normal.y);

    texCoord = vec2(uvPos.x, uvPos.y);
    //uvPos;    

    fragPos = vec3(usedModelMat * vec4(position, 1));
    
    mat3 normalMatrix = transpose(inverse(mat3(usedModelMat)));
    fragNormal = normalize(normalMatrix * normal);

}