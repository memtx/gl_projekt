#version 330 core

#define DEG2RADIAN 0.0174533f

uniform float ambientStrength = 0.1f;
uniform float specularStrength = 0.5f;
uniform int specularPower = 32;
uniform vec3 objectColor = vec3(-1);
//uniform vec3 attenuationFactors = vec3(1.0, 0.09, 0.032);

struct Light
{
    vec3 Pos;
    vec3 Dir;
    vec3 Color;
    vec3 Attenuation;
    float Angle;
    int Type; // POINT, DIR, SPOT
    bool Active;
};

#define MAX_LIGHTS 32
uniform Light lights[MAX_LIGHTS];

uniform vec3 cameraPos = vec3(0);

uniform sampler2D texture0;

in vec3 fragNormal;
in vec3 fragPos;
in vec2 texCoord;
in vec3 vertexColor;

out vec4 FragColor;

float attenuation(float d, float c, float l, float q)
{
    // d = distance from the light to the fragment
    // c = constant attenuation factor
    // l = linear attenuation factor
    // q = quadratic attenuation factor
    float att=1.0/ (c + l*d + q*d*d);
    return clamp(att , 0.0 , 1.0);
}

void main()
{
    vec3 ambient = ambientStrength * vec3(1,1,1); //ambient light color

    vec3 norm = normalize(fragNormal);

    float diffTotal = 0;
    float specTotal = 0;
    float maxAttenuation = 0;

    vec3 diffuse = vec3(0.0001);// diffTotal * vec3(1, 1, 1)*0.6; //diffuse light color
    vec3 specular = vec3(0.0001);// specularStrength *specTotal * vec3(1,1,1); //specular light color                

    float edgeIntensityMult = 1;

    for(int i=0; i<MAX_LIGHTS; i++)
    {
        if(lights[i].Active)
        switch(lights[i].Type)
        {
            case 0: // POINT
            {
                float att = attenuation(distance(lights[i].Pos,fragPos), lights[i].Attenuation.x, lights[i].Attenuation.y, lights[i].Attenuation.z);
                maxAttenuation = max(att, maxAttenuation);


                vec3 lightDir = normalize(lights[i].Pos - fragPos);
                float diff = max(dot(norm, lightDir), 0.0f);
                //diffTotal += diff*att;
                diffuse += diff*att*lights[i].Color;

                vec3 viewDir = normalize(cameraPos - fragPos);
                vec3 halfwayDir = normalize(lightDir+viewDir);

                float spec = pow(max(dot(norm, halfwayDir), 0.0), specularPower);

                //fix for light that shouldnt be visible
                spec *= max(dot(fragNormal, lightDir),0);
                    

                specTotal += spec*att;
                specular += spec*att*lights[i].Color;

                break;
            }
            case 1: // DIR
            {
                vec3 lightDir = normalize(lights[i].Dir);
                float diff = max(dot(norm, lightDir), 0.0f);
                diffTotal += diff;
                diffuse += diff*lights[i].Color*0.8;

                vec3 viewDir = normalize(cameraPos - fragPos);
                vec3 halfwayDir = normalize(lightDir+viewDir);

                float spec = pow(max(dot(norm, halfwayDir), 0.0), specularPower);

                spec *= max(dot(fragNormal, lightDir),0);

                specTotal += spec;
                 specular += spec*lights[i].Color*0.8;



                break;
            }
            case 2: // SPOT
            {
                float att = attenuation(distance(lights[i].Pos,fragPos), lights[i].Attenuation.x, lights[i].Attenuation.y, lights[i].Attenuation.z);
                maxAttenuation += max(att, maxAttenuation);

                vec3 lightDir = normalize(lights[i].Dir);
                float diff = max(dot(norm, lightDir), 0);
                

                vec3 viewDir = normalize(cameraPos - fragPos);
                vec3 halfwayDir = normalize(lightDir+viewDir);

                float spec = pow(max(dot(norm, halfwayDir), 0.0), specularPower);

                spec *= max(dot(fragNormal, lightDir),0);

                float spotDot = dot( lightDir, normalize(lights[i].Pos-fragPos)); 
                if(spotDot > cos(DEG2RADIAN*lights[i].Angle))
                {
                    edgeIntensityMult = (spotDot - cos(lights[i].Angle*DEG2RADIAN)) / (1.0 - cos(lights[i].Angle*DEG2RADIAN));
                    edgeIntensityMult = clamp ( edgeIntensityMult , 0.0 , 1.0);
                
                
                    maxAttenuation = max(att, maxAttenuation);

                    //diffTotal += diff*att;
                    //specTotal += spec*att;
                    diffuse += diff*lights[i].Color*att * edgeIntensityMult;
                    specular += spec*lights[i].Color*att * edgeIntensityMult;

                    //diffuse *= edgeIntensityMult;
                    //specular *= edgeIntensityMult;

                    //diffuse = mix(diffuse, diff*lights[i].Color, 1/(i+1));
                    //specular = mix(specular, spec*lights[i].Color, 1/(i+1));
                }

                break;
            }
        }
    }

    
    
    //diffuse *= 0.6;
    specular *= specularStrength;



    //diffuse = (vec3(0.3));
    //maxAttenuation = 1;
    //specular = vec3(1);

    //vec3 I = normalize(fragPos - cameraPos);
    //float refl = dot(reflect(I, norm), lightDir);
    
    //if(objectColor == vec3(-1))
    
    //ambient *= maxAttenuation;
    if(objectColor == vec3(-1)) //texture
        FragColor = texture(texture0, texCoord)*vec4((ambient+diffuse+specular), 1);
    else if(objectColor == vec3(-2)) //vert color
        FragColor = vec4(vertexColor,1) * vec4((ambient+diffuse+specular), 1);
    else if(objectColor == vec3(-3)) //normal as color
        FragColor = vec4(norm,1) * vec4((ambient+diffuse+specular), 1);    
    else    //obj color
        FragColor = vec4(objectColor,1) * vec4((ambient+diffuse+specular), 1);
    
}