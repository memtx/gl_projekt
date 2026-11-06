#version 330 core

uniform samplerCube texture0;
in vec3 TexCoord;

out vec4 FragColor;

void main()
{
    FragColor = 
    //vec4(1,1,0,1);
    texture(texture0, TexCoord);
    //vec4(TexCoord,1);

    //vec4((ambient+diffuse+specular)*att, 1)*
    //vec4(texPos.x, texPos.y, 0,1);
}