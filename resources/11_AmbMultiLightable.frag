#version 330 core

uniform float ambientStrength = 0.3f;
uniform vec3 objectColor = vec3(-1);
//uniform vec3 attenuationFactors = vec3(1.0, 0.09, 0.032);

uniform sampler2D texture0;

in vec3 fragNormal;
in vec3 fragPos;
in vec2 texCoord;
in vec3 vertexColor;

out vec4 FragColor;

void main()
{
    vec3 ambient = ambientStrength * vec3(1,1,1); //ambient light color

    if(objectColor == vec3(-1)) //texture
        FragColor = texture(texture0, texCoord)*vec4((ambient), 1);
    else if(objectColor == vec3(-2)) //vert color
        FragColor = vec4(vertexColor,1) * vec4((ambient), 1);
    else    //obj color
        FragColor = vec4(objectColor,1) * vec4((ambient), 1);
    
}