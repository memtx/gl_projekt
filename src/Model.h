#pragma once

#include <string>

#include "Application.h"
#include "AbstractTexture.h"
#include "ShaderProgram.h"
#include "Material.h"

class AbstractTexture;
class ShaderProgram;
class Material;

enum ModelDataLayout
{
    L_3COORD,
    L_3COORD3NORMAL,
    L_3COORD3NORMAL3VERTCOLOR,
    L_3COORD3NORMAL2UV,
};

class Model
{
private:

     GLuint VBO; //vertex buffer object, vpodstatě pointer/index na paměť ke které nemáme přístup
     GLuint VAO; //vertex array object, na parsování dat v bufferu
    GLuint InstVBO;
public:
    const GLenum gl_drawType;
    const ModelDataLayout modelLayout;
    const size_t dataSize;
    std::vector<AbstractTexture*> textures;
    
    ShaderProgram *shaderProgram;
    Material *material;

    Model(const float *data, int sizeOfData, ModelDataLayout modelDataLayout = ModelDataLayout::L_3COORD3NORMAL, std::vector<AbstractTexture*> textures = std::vector<AbstractTexture*>(), ShaderProgram *sp = nullptr, Material *mat = nullptr, GLenum gl_drawType = GL_TRIANGLES);
    void bindVAO() { glBindVertexArray(VAO); }
    void bindInstVBO() {glBindBuffer(GL_ARRAY_BUFFER, InstVBO);}
    static void unbindVAO(){ glBindVertexArray(0); }
    static void unbindVBO(){glBindBuffer(GL_ARRAY_BUFFER, 0);}
};