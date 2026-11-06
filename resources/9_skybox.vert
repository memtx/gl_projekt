#version 330 core

uniform mat4 modelMatrix = mat4(1.0f);
uniform mat4 viewMatrix = mat4(1.0f);
uniform mat4 projectionMatrix = mat4(1.0f);

layout (location = 0) in vec3 position;

out vec3 TexCoord;

mat4 clearedPosition(mat4 i)
{
    return mat4(
        i[0][0],i[0][1],i[0][2], 0,
        i[1][0],i[1][1],i[1][2], 0,
        i[2][0],i[2][1],i[2][2], 0,
        0,      0,      0,      i[3][3]
       );
       
    //basically just this, but the last diagonal component is left the same. (I don't see any difference either way though)
    //return mat4(mat3(i));
}

void main()
{
    mat4 test = clearedPosition(viewMatrix);
    
    gl_Position = projectionMatrix * test * vec4(position, 1);
    
    TexCoord = vec3(position.x, position.y, position.z);
    //uvPos;   
}