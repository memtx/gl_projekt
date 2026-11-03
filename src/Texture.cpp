#include "Texture.h"

Texture::Texture(std::string path)
{
    
    data = stbi_load(path.c_str(), &width, &height, &channels, 4);
 
    if(!data)
        logger.Warn("Couldn't load texture");

    //glActiveTexture()
}