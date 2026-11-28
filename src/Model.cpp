#include "Model.h"

Model::Model(const float *data, int sizeOfData, ModelDataLayout modelDataLayout, std::vector<AbstractTexture*> texs, ShaderProgram *sp, Material* mat, GLenum drawType) 
 : gl_drawType(drawType), modelLayout(modelDataLayout), dataSize(sizeOfData)
{
    textures = std::vector<AbstractTexture*>(texs);
    shaderProgram = sp;
    material = mat;

	//vertex buffer object (VBO)
	glGenBuffers(1, &VBO); // generate the VBO
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, dataSize, data, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    //Vertex Array Object (VAO)
	glGenVertexArrays(1, &VAO); //generate the VAO
	glBindVertexArray(VAO); //bind the VAO


    //bufer for instance model matrices
    glGenBuffers(1, &InstVBO);
    //glBindBuffer(GL_ARRAY_BUFFER, InstVBO);
    
    //glm::mat4 arrTest[MAX_INSTANCES] = {mat4(1), mat4(1)};
    
    //glBufferData(GL_ARRAY_BUFFER, sizeof(glm::mat4)*MAX_INSTANCES, &arrTest[0], GL_STATIC_DRAW); //probably don't need when we aren't actually passing in anything yet
    //glm::vec4 arrTest[4] = {glm::vec4(1,0,0,0), glm::vec4(0,1,0,0), glm::vec4(0,0,1,0), glm::vec4(0,0,0,1)};
    //float arrTest[16] = {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};//{1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
    //glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec4), &arrTest, GL_STATIC_DRAW);
    //glBindBuffer(GL_ARRAY_BUFFER, 0);

    
    //instance attributes (currently just a mat4 divided into 4*vec4)
    glEnableVertexAttribArray(4); //location one higher in case I need to add model data layout with 4 attributes
    glEnableVertexAttribArray(5);
    glEnableVertexAttribArray(6);
    glEnableVertexAttribArray(7);
    glBindBuffer(GL_ARRAY_BUFFER, InstVBO);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(16), (GLvoid*)0);
    glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(16), (GLvoid*)((4) * sizeof(float)));
    glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(16), (GLvoid*)((8) * sizeof(float)));
    glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(16), (GLvoid*)((12)* sizeof(float)));
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    //glBindBuffer(GL_ARRAY_BUFFER, VBO);
            

    //glBindBuffer(GL_ARRAY_BUFFER, 0);


    switch(modelLayout)
    {
        case ModelDataLayout::L_3COORD:
            glEnableVertexAttribArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, VBO);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (GLvoid*)0);     
            break;

        case ModelDataLayout::L_3COORD3NORMAL:
            glEnableVertexAttribArray(0); //pos  //enable vertex attributes
            glEnableVertexAttribArray(1); //normals
            glBindBuffer(GL_ARRAY_BUFFER, VBO); //bind bound vertex array (VAO) to buffer to read
            
            // index, number of components, data type, normalized, vertex stride (size of jump to next group), individual attribute offset
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(6), (GLvoid*)0);     
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(GLfloat)*(6), (GLvoid*)(3 * sizeof(float)));
            

            break;

        case ModelDataLayout::L_3COORD3NORMAL3VERTCOLOR:
            glEnableVertexAttribArray(0); //pos 
            glEnableVertexAttribArray(1); //normals
            glEnableVertexAttribArray(2); //vertColor
            glBindBuffer(GL_ARRAY_BUFFER, VBO);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (GLvoid*)0);     
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (GLvoid*)(3 * sizeof(float)));
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (GLvoid*)(6 * sizeof(float)));
            break; 

        case ModelDataLayout::L_3COORD3NORMAL2UV:
            glEnableVertexAttribArray(0); //pos 
            glEnableVertexAttribArray(1); //normals
            glEnableVertexAttribArray(2); //uv
            glBindBuffer(GL_ARRAY_BUFFER, VBO);

            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (GLvoid*)0);     
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (GLvoid*)(3 * sizeof(float)));
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (GLvoid*)(6 * sizeof(float)));
            break;

        default: 
            printf("error creating model, invalid model type!\n");
            exit(EXIT_FAILURE);
    }

    
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    glVertexAttribDivisor(4,1);
    glVertexAttribDivisor(5,1);
    glVertexAttribDivisor(6,1);
    glVertexAttribDivisor(7,1);

    glBindVertexArray(0);
}
