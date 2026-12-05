//opengl minimálně 3.3, ideálně 4.6
#pragma once

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <functional>
#include <random>
#include <time.h>

//include glad
//#include <glad/include/glad/glad.h>
#include <glad/include/glad/gl.h>
//Include GLFW  
#include <GLFW/glfw3.h>  
//Include GLM    
#include <glm/vec3.hpp> // glm::vec3
#include <glm/vec4.hpp> // glm::vec4
#include <glm/mat4x4.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale, glm::perspective
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr
#include <glm/ext/matrix_projection.hpp>
#include <stbImage/stb/stb_image.h>

#include "Event.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Transform.h"
#include "DynamicTransform.h"
#include "Model.h"
#include "DrawableObject.h"
#include "Scene.h"
#include "Log.h"
#include "Camera.h"
#include "Material.h"
#include "MaterialProperty.h"
#include "AbstractTexture.h"
#include "Light.h"
#include "Texture.h"
#include "CubeMap.h"

#include "Input.h"

class Scene;
class Shader;
class ShaderProgram;
class Transform;
class DynamicTransform;
class Model;
class Camera;
class AbstractTexture;
class Texture;
class CubeMap;
class DrawableObject;

enum AppModels
{
	MDL_TRIANGLE,
    MDL_TREE,
	MDL_LOGIN,
	MDL_BUSHES,
	MDL_PLAIN,
    MDL_PLAIN_TEX,
	MDL_SPHERE,
    MDL_EARTH,
    MDL_SUN,
    MDL_MOON,
    MDL_CLOCK,
    MDL_DINO,
    MDL_DINO_TEX,
    MDL_SUZY_FLAT,
    MDL_SPHERE_AMB,
    MDL_SPHERE_PH,
    MDL_SPHERE_LAM,
    MDL_SUZY_SMOOTH,
    MDL_SHREK,
    MDL_FIONA,
    MDL_TOILET,
    MDL_SKYBOX,
    MDL_SKYBOX_NIGHT,
    MDL_CLASSROOM,
    MDL_WHITEBOARD,
    MDL_DOOR,
    MDL_DOORFRAME,
    MDL_JOOMBA,
    MDL_CAR,
    MDL_TERRAIN,
    MDL_TRACK,
    MDL_COUNT 
};

enum AppShaders
{
    S_BASE_FRAG,
    S_MATS_VERTEX,
    S_MATSNORMAL_VERTEX,
    S_CLOCK_VERTEX,
    S_TREE_VERTEX,
    S_LIGHTABLE_VERTEX,
    S_AMBIENT_FRAG,
    S_DIFFUSE_FRAG,
    S_PHONG_FRAG,
    S_BLINNPHONG_FRAG,
    S_REFLECTOR_FRAG,
    S_BPDISTANCE_FRAG,
    S_AMBTEXTURED_FRAG,
    S_BPTEXTURED_FRAG,
    S_TEXTURABLE_VERTEX,
    S_BPMULTILIGHTABLE_FRAG,
    S_PHMULTILIGHTABLE_FRAG,
    S_LAMMULTILIGHTABLE_FRAG,
    S_AMBMULTILIGHTABLE_FRAG,
    S_BPINST_TREE_VERTEX,
    S_BPINST_VERTEX,
    S_BPINST_VCOL_VERTEX,
    S_SKYBOX_FRAG,
    S_SKYBOX_VERTEX,
    S_COUNT 
};
 
enum AppShaderPrograms
{
    SP_FULLMATS,
    SP_FULLMATSNORMAL,
    SP_TREESPLIT,
    SP_CLOCK,
    SP_AMBIENT,
    SP_DIFFUSE,
    SP_PHONG,
    SP_BLINNPHONG,
    SP_REFLECTOR,
    SP_BPDISTANCE,
    SP_BPTREE,
    SP_BPTEXTURED,
    SP_AMBTEXTURED,
    SP_BPLIGHTS,
    SP_SKYBOX,
    SP_BPINSTANCED,
    SP_BPTREEINSTANCED,
    SP_PHINSTANCED,
    SP_LAMINSTANCED,
    SP_AMBINSTANCED,
    SP_COUNT
};

enum Materials
{
    MAT_EMPTY,
    MAT_FULLBRIGHT_VERTCOLORED,
    MAT_FULLBRIGHT_COLORED,
    MAT_DIFFUSE,
    MAT_PHONG,
    MAT_BLINNPHONG,
    MAT_REFLECTOR,
    MAT_BPATTENUATION,
    MAT_OBJCOLOR_GREEN,
    MAT_BPATTENUATION_NORM,
    MAT_BPTEXTURED,
    MAT_BPVERTCOLORED,
    MAT_NORMAL_COLORED,
    MAT_COUNT
};

enum Textures
{
    TEX_TEST,
    TEX_DINO_ALBEDO,
    TEX_SHREK_ALBEDO,
    TEX_FIONA_ALBEDO,
    TEX_TOILET_ALBEDO,
    TEX_CLASSROOM_ALBEDO,
    TEX_WHITEBOARD_ALBEDO,
    TEX_DOOR_ALBEDO,
    TEX_SKYBOX,
    TEX_SKYBOX_NIGHT,
    TEX_JOOMBA_ALBEDO,
    TEX_GRASS_ALBEDO,
    TEX_CAR_ALBEDO,
    TEX_TRACK_ALBEDO,
    TEX_COUNT
};


extern class Application
{
private:
    std::vector<Model*> models = std::vector<Model*>(MDL_COUNT);
    std::vector<Shader*> shaders = std::vector<Shader*>(S_COUNT);
    std::vector<ShaderProgram*> shaderPrograms = std::vector<ShaderProgram*>(SP_COUNT);
    std::vector<Material*> materials = std::vector<Material*>(MAT_COUNT);
    std::vector<AbstractTexture*> textures = std::vector<AbstractTexture*>(TEX_COUNT);

public:
    // Pointer to the GLFW window
	GLFWwindow *window;
    Scene *lastScene;
    Scene *rootScene;
    std::vector<Scene*> scenes = std::vector<Scene*>(); 
    Transform *controlledTransform;
    Camera *cam;

    static const char* modelNames[];

    float globalLightIntensity;
    double deltaTime;

    ~Application();

    //initialize openGL and its libraries. exits on failure.
    void Init(int width, int height, float fov, const char *windowName);
    void RunLoop();

    void LoadModels();
    void LoadShaders();
    void LoadObjects();
    void LoadMaterials();
    void LoadTextures();

    void LoadInstancesOfScene(Scene* scene);

    vec3 Unproject(vec3 pos);

    int AddObjectExternally(int modelIdx, Transform t );
    void RemoveObjectExternally(int id);
    DrawableObject* GetObjectExternally(int id);

    void CurrentSceneCheck();
    void SetGlobalLightIntensity(float intensity);
    void SetAttenuationMultiplier(float mult);

    std::function<void()> callback_preDraw;
    std::function<void()> callback_postDraw;
    void (*callback_keyPress)(GLFWwindow* window, int key, int scancode, int action, int mods); //has to be set before running app->init()!!!!!
} app;
