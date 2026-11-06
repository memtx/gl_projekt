#include "CubeMap.h"

CubeMap::CubeMap(std::string posX, std::string negX, std::string posY, std::string negY, std::string posZ, std::string negZ) 
{
    std::string arr[6] = {posX, negX, posY, negY, posZ, negZ};
    int dirs[6] = {GL_TEXTURE_CUBE_MAP_POSITIVE_X, GL_TEXTURE_CUBE_MAP_NEGATIVE_X, GL_TEXTURE_CUBE_MAP_POSITIVE_Y, GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, GL_TEXTURE_CUBE_MAP_POSITIVE_Z, GL_TEXTURE_CUBE_MAP_NEGATIVE_Z };

    glGenTextures(1, &texID);
    //glActiveTexture(activeTexture);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texID);
    
    for(int i=0; i<6; i++)
    {
        unsigned char* data;
        data = stbi_load(arr[i].c_str(), &width, &height, &channels, 4);
    
        if(!data)
        {
            logger.Warn("Couldn't load cubeMap texture");
        }
        else
        {
            glTexImage2D(dirs[i], 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        }
        stbi_image_free(data);
    }
    glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
}

void CubeMap::bindToTextureIndex(int index)
{
    glActiveTexture(GL_TEXTURE0+index);
    glBindTexture(GL_TEXTURE_CUBE_MAP, texID);
}