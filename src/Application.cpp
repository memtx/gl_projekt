#include "Application.h"

#include "models/bushes.h" //models are 3xfloat (pos), 3xfloat (normal)
#include "models/triangle.h"
#include "models/sphere.h" 
#include "models/tree.h"
#include "models/OpenGL.h"
#include "models/plain.h"
#include "models/vsbLogin.h"
#include "models/earth.h"
#include "models/sun.h"
#include "models/moon.h"
#include "models/clock.h"
#include "models/dino.h"
#include "models/plainTex.h"
#include "models/dinoTex.h"
#include "models/suzi_flat.h"
#include "models/suzi_smooth.h"
#include "models/shrek.h"
#include "models/fiona.h"
#include "models/toilet.h"
#include "models/joomba.h" 
#include "models/unitCube.h"
#include "models/SM_Door.h"
#include "models/SM_DoorFrame.h"
#include "models/whiteboard.h"
#include "models/classroom.h"
#include "models/terrain.h"
#include "models/car.h"

Application::~Application() 
{
	for(auto o : models)
		delete o;
		
	for(auto o : shaders)
		delete o;

	for(auto o : shaderPrograms)
		delete o;	

	for(auto o : materials)
		delete o;

	for(auto o : scenes)
		delete o;

	for(auto o : textures)
		delete o;

	delete controlledTransform;
	delete Material::defaultMat;
}

void Application::Init(int width, int height, float fov, const char *windowName)
{
	//==== GL INIT ====

    // Initialize GLFW
	if (!glfwInit())
		exit(EXIT_FAILURE);

	//Initialization of a specific version
	/*
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, 
	GLFW_OPENGL_CORE_PROFILE);  //*/
	this->cam = new Camera(vec3(0,5,0), vec3(0), vec2(width, height), 60.0f);
	glfwWindowHint(GLFW_SAMPLES, 4);

	this->window = glfwCreateWindow(cam->GetAspectRatio().x, cam->GetAspectRatio().y, windowName, NULL, NULL);
	if (!this->window)
	{
		glfwTerminate();
		exit(EXIT_FAILURE); 
	}

    glfwMakeContextCurrent(this->window);
	glfwSwapInterval(0); //1 for vsync, 0 for none (or to fix lag)

    // Initialize GLAD and load OpenGL function pointers
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		//return -1;
        exit(EXIT_FAILURE);
	}

	// Get version info
	printf("OpenGL Version: %s\n", glGetString(GL_VERSION));
	printf("Vendor %s\n", glGetString(GL_VENDOR));
	printf("Renderer %s\n", glGetString(GL_RENDERER));
	printf("GLSL %s\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	int major, minor, revision;
	glfwGetVersion(&major, &minor, &revision);
	printf("Using GLFW %i.%i.%i\n", major, minor, revision);
 
    glEnable(GL_DEPTH_TEST);
	glEnable(GL_MULTISAMPLE);
	glEnable(GL_STENCIL_TEST);
	glStencilOp ( GL_KEEP , GL_KEEP , GL_REPLACE );

	//==== APP INIT ====
	globalLightIntensity = 1;

	srand(time(NULL));
    rootScene = nullptr;
	lastScene = nullptr;

	glfwSetCursorPosCallback(this->window, input.cursor_callback);
	glfwSetKeyCallback(this->window, input.keypress_callback); //callback is set so I can't change it later, even with a pointer
	glfwSetMouseButtonCallback(this->window, input.button_callback);
	glfwSetWindowSizeCallback(this->window, input.resize_callback);
	glfwSetScrollCallback(this->window, input.scroll_callback);
}


void Application::LoadShaders()
{
	shaders[S_BASE_FRAG] = 			new Shader(GL_FRAGMENT_SHADER, "resources/1_basic.frag");
	shaders[S_MATS_VERTEX] = 		new Shader(GL_VERTEX_SHADER, "resources/6_transfColorCamera.vert");
	shaders[S_MATSNORMAL_VERTEX] = 	new Shader(GL_VERTEX_SHADER, "resources/6_transfNormalCamera.vert");
	shaders[S_CLOCK_VERTEX] = 		new Shader(GL_VERTEX_SHADER, "resources/6_clockColorCamera.vert");
	shaders[S_TREE_VERTEX] = 		new Shader(GL_VERTEX_SHADER, "resources/6_transfTreeSplit.vert");
	shaders[S_LIGHTABLE_VERTEX] = 	new Shader(GL_VERTEX_SHADER, "resources/7_lightable.vert");
	shaders[S_AMBIENT_FRAG] = 		new Shader(GL_FRAGMENT_SHADER, "resources/7_ambient.frag");
	shaders[S_DIFFUSE_FRAG] = 		new Shader(GL_FRAGMENT_SHADER, "resources/7_diffuse.frag");
	shaders[S_PHONG_FRAG] = 		new Shader(GL_FRAGMENT_SHADER, "resources/7_phong.frag");
	shaders[S_BLINNPHONG_FRAG] = 	new Shader(GL_FRAGMENT_SHADER, "resources/7_blinnPhong.frag");
	shaders[S_REFLECTOR_FRAG] = 	new Shader(GL_FRAGMENT_SHADER, "resources/7_reflector.frag");
	shaders[S_BPDISTANCE_FRAG] = 	new Shader(GL_FRAGMENT_SHADER, "resources/8_BPAttenuation.frag");
	shaders[S_AMBTEXTURED_FRAG] =	new Shader(GL_FRAGMENT_SHADER, "resources/9_AmbientTextured.frag");
	shaders[S_BPTEXTURED_FRAG] = 	new Shader(GL_FRAGMENT_SHADER, "resources/9_BPTextured.frag");
	shaders[S_TEXTURABLE_VERTEX] = 	new Shader(GL_VERTEX_SHADER, "resources/9_texturable.vert");
	shaders[S_SKYBOX_FRAG] = 		new Shader(GL_FRAGMENT_SHADER, "resources/9_skybox.frag");
	shaders[S_SKYBOX_VERTEX] = 		new Shader(GL_VERTEX_SHADER, "resources/9_skybox.vert");
	shaders[S_BPMULTILIGHTABLE_FRAG]=new Shader(GL_FRAGMENT_SHADER, "resources/10_BPMultiLightable.frag");
	shaders[S_BPINST_TREE_VERTEX] = new Shader(GL_VERTEX_SHADER, "resources/11_BPInstancableTree.vert");
	shaders[S_BPINST_VERTEX] = 		new Shader(GL_VERTEX_SHADER, "resources/11_BPInstancable.vert");
	shaders[S_BPINST_VCOL_VERTEX] = new Shader(GL_VERTEX_SHADER, "resources/11_BPInstancableVertCol.vert");
	shaders[S_PHMULTILIGHTABLE_FRAG]=new Shader(GL_FRAGMENT_SHADER, "resources/11_PhongMultiLightable.frag");
	shaders[S_LAMMULTILIGHTABLE_FRAG]=new Shader(GL_FRAGMENT_SHADER, "resources/11_LamMultiLightable.frag");
	shaders[S_AMBMULTILIGHTABLE_FRAG]=new Shader(GL_FRAGMENT_SHADER, "resources/11_AmbMultiLightable.frag");

	
	shaderPrograms[SP_FULLMATS] = 		new ShaderProgram(cam, 2, shaders[S_BASE_FRAG], shaders[S_MATS_VERTEX]);
	shaderPrograms[SP_FULLMATSNORMAL] = new ShaderProgram(cam, 2, shaders[S_BASE_FRAG], shaders[S_MATSNORMAL_VERTEX]);
	shaderPrograms[SP_CLOCK] = 			new ShaderProgram(cam, 2, shaders[S_BPDISTANCE_FRAG], shaders[S_CLOCK_VERTEX]);
	shaderPrograms[SP_TREESPLIT] = 		new ShaderProgram(cam, 2, shaders[S_BASE_FRAG], shaders[S_TREE_VERTEX]);
	shaderPrograms[SP_AMBIENT] = 		new ShaderProgram(cam, 2, shaders[S_AMBIENT_FRAG], shaders[S_BPINST_VCOL_VERTEX]);
	shaderPrograms[SP_DIFFUSE] = 		new ShaderProgram(cam, 2, shaders[S_DIFFUSE_FRAG], shaders[S_LIGHTABLE_VERTEX]);
	shaderPrograms[SP_PHONG] = 			new ShaderProgram(cam, 2, shaders[S_PHONG_FRAG], shaders[S_LIGHTABLE_VERTEX]);
	shaderPrograms[SP_BLINNPHONG] = 	new ShaderProgram(cam, 2, shaders[S_BLINNPHONG_FRAG], shaders[S_LIGHTABLE_VERTEX]);
	shaderPrograms[SP_REFLECTOR] = 		new ShaderProgram(cam, 2, shaders[S_REFLECTOR_FRAG], shaders[S_LIGHTABLE_VERTEX]);
	shaderPrograms[SP_BPDISTANCE] = 	new ShaderProgram(cam, 2, shaders[S_BPDISTANCE_FRAG], shaders[S_LIGHTABLE_VERTEX]);
	shaderPrograms[SP_BPTREE] =  		new ShaderProgram(cam, 2, shaders[S_BPMULTILIGHTABLE_FRAG], shaders[S_BPINST_TREE_VERTEX]);
	shaderPrograms[SP_AMBTEXTURED] = 	new ShaderProgram(cam, 2, shaders[S_AMBTEXTURED_FRAG], shaders[S_TEXTURABLE_VERTEX]);
	shaderPrograms[SP_BPTEXTURED] = 	new ShaderProgram(cam, 2, shaders[S_BPTEXTURED_FRAG], shaders[S_TEXTURABLE_VERTEX]);
	shaderPrograms[SP_BPLIGHTS] = 		new ShaderProgram(cam, 2, shaders[S_BPMULTILIGHTABLE_FRAG], shaders[S_TEXTURABLE_VERTEX]);
	shaderPrograms[SP_BPINSTANCED] = 	new ShaderProgram(cam, 2, shaders[S_BPMULTILIGHTABLE_FRAG], shaders[S_BPINST_VERTEX]);
	shaderPrograms[SP_BPTREEINSTANCED] =new ShaderProgram(cam, 2, shaders[S_BPMULTILIGHTABLE_FRAG], shaders[S_BPINST_TREE_VERTEX]);
	shaderPrograms[SP_SKYBOX] = 		new ShaderProgram(cam, 2, shaders[S_SKYBOX_FRAG], shaders[S_SKYBOX_VERTEX]);
	shaderPrograms[SP_PHINSTANCED] = 	new ShaderProgram(cam, 2, shaders[S_PHMULTILIGHTABLE_FRAG], shaders[S_BPINST_VERTEX]);
	shaderPrograms[SP_LAMINSTANCED] = 	new ShaderProgram(cam, 2, shaders[S_LAMMULTILIGHTABLE_FRAG], shaders[S_BPINST_VERTEX]);
	shaderPrograms[SP_AMBINSTANCED] = 	new ShaderProgram(cam, 2, shaders[S_AMBMULTILIGHTABLE_FRAG], shaders[S_BPINST_VERTEX]);
	
} 


void Application::LoadTextures()
{
	//skybox potřebuje nepřevrácené textury
	textures[TEX_SKYBOX] = new CubeMap("resources/skybox/posx.jpg","resources/skybox/negx.jpg", "resources/skybox/posy.jpg", "resources/skybox/negy.jpg", "resources/skybox/posz.jpg","resources/skybox/negz.jpg");
	textures[TEX_SKYBOX_NIGHT] = new CubeMap("resources/skybox/night_posx.png","resources/skybox/night_negx.png", "resources/skybox/night_posy.png", "resources/skybox/night_negy.png", "resources/skybox/night_posz.png","resources/skybox/night_negz.png");

	stbi_set_flip_vertically_on_load(true);
	textures[TEX_TEST] = new Texture(std::string("resources/textures/cattransmission.jpeg"));
	textures[TEX_DINO_ALBEDO] = new Texture(std::string("resources/textures/dino_albedo.jpg"));
	textures[TEX_SHREK_ALBEDO] = new Texture(std::string("resources/textures/shrek_albedo.png"));
	textures[TEX_FIONA_ALBEDO] = new Texture(std::string("resources/textures/fiona_albedo.png"));	
	textures[TEX_TOILET_ALBEDO] = new Texture(std::string("resources/textures/toilet_albedo.jpg"));
	textures[TEX_JOOMBA_ALBEDO] = new Texture(std::string("resources/textures/joomba_albedo.png"));
	textures[TEX_CLASSROOM_ALBEDO] = new Texture(std::string("resources/textures/classroom_albedo.png"));
	textures[TEX_DOOR_ALBEDO] = new Texture(std::string("resources/textures/SM_door_albedo.png"));
	textures[TEX_WHITEBOARD_ALBEDO] = new Texture(std::string("resources/textures/whiteboard_text.png"));
	textures[TEX_GRASS_ALBEDO] = new Texture(std::string("resources/textures/grass.png"));
	textures[TEX_TRACK_ALBEDO] = new Texture(std::string("resources/textures/track.png"));
	textures[TEX_CAR_ALBEDO] = new Texture(std::string("resources/textures/car_albedo.png"));
}

void Application::LoadMaterials()
{
	materials[MAT_FULLBRIGHT_VERTCOLORED] = (new Material())
		->AddProperty("ambientStrength", 1.0f)
		->AddProperty("objectColor", vec3(-2));

	materials[MAT_FULLBRIGHT_COLORED] = (new Material())
		->AddProperty("ambientStrength", 1.0f)
		->AddProperty("objectColor", vec3(0.3));
	
	materials[MAT_PHONG] = (new Material())
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(0.3f))
		->AddProperty("specularStrength", 1.0f)
		->AddProperty("specularPower", 8);

	materials[MAT_BLINNPHONG] = (new Material())
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(0.3f))
		->AddProperty("specularStrength", 1.0f)
		->AddProperty("specularPower", 1);

	materials[MAT_REFLECTOR] = (new Material()) 	//cool effect, see .frag for details
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(0.3f))
		->AddProperty("specularStrength", 0.5f)
		->AddProperty("specularPower", 32);

	materials[MAT_DIFFUSE] = (new Material())
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(0.3f));

	materials[MAT_BPATTENUATION] = (new Material())
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(-2))
		->AddProperty("specularStrength", 0.5f)
		->AddProperty("specularPower", 16);
//		->AddProperty("attenuationFactors", vec3(1,0.09, 0.332));


	materials[MAT_BPATTENUATION_NORM] = (new Material())
		->AddProperty("ambientStrength", 0.3f)
		->AddProperty("objectColor", vec3(-3))
		->AddProperty("specularStrength", 0.5f)
		->AddProperty("specularPower", 16);


	materials[MAT_OBJCOLOR_GREEN] = (new Material())
		->AddProperty("ambientStrength", 0.1f)
		->AddProperty("objectColor", vec3(0.1,0.9,0.1))
		->AddProperty("specularStrength", 0.05f)
		->AddProperty("specularPower", 16);

	materials[MAT_BPTEXTURED] = (new Material())
		->AddProperty("ambientStrength", 0.1f)
		->AddProperty("specularPower", 16)
		->AddProperty("specularStrength", 0.05f)
		->AddProperty("objectColor", vec3(-1));
	
	materials[MAT_BPVERTCOLORED] = (new Material())
		->AddProperty("ambientStrength", 0.1f)
		->AddProperty("objectColor", vec3(-2))
		->AddProperty("specularStrength", 0.05f)
		->AddProperty("specularPower", 16);
		//->AddProperty("attenuationFactors", vec3(0.1635, 0.0147, 0.0542))
		
}

//for tweaks only
void Application::SetGlobalLightIntensity(float intensity)
{
	//logger.Info("setting attenuation to [%f,%f,%f]", 1*intensity,0.09*intensity,0.332*intensity);
	logger.Info("setting spec strength to %f", intensity);
	
	//for(auto light : rootScene.)
	
	for(Material* m : materials)
	{
		if(m)
			//m->SetProperty("attenuationFactors", vec3(1*intensity,0.09*intensity,0.332*intensity));
			m->SetProperty("specularStrength", intensity);
	}
			
}

void Application::SetAttenuationMultiplier(float mult)
{
	//logger.Info("setting attenuation to [%f,%f,%f]", 1*intensity,0.09*intensity,0.332*intensity);
	logger.Info("setting attenuation mul to %f", mult);
	
	for(Material* m : materials)
	{
		if(m)
			m->SetProperty("attenuationFactors", vec3(1,0.09, 0.332)*mult);
	}
}

void Application::LoadModels() 
{
	models[MDL_TRIANGLE] = 	new Model(triangle, sizeof(triangle), 	L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_FULLMATS]);
	models[MDL_TREE] = 		new Model(tree, 	sizeof(tree),  	  	L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_BPTREEINSTANCED], materials[MAT_BPVERTCOLORED]);
	models[MDL_LOGIN] = 	new Model(vsbLogin, sizeof(vsbLogin), 	L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_FULLMATS]);
	models[MDL_BUSHES] = 	new Model(bushes, 	sizeof(bushes),   	L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_BPINSTANCED], materials[MAT_OBJCOLOR_GREEN]);
	models[MDL_PLAIN] = 	new Model(plain, 	sizeof(plain),    	L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_BPINSTANCED], materials[MAT_OBJCOLOR_GREEN]);
	models[MDL_PLAIN_TEX] = new Model(plainTex, sizeof(plainTex), 	L_3COORD3NORMAL2UV, {textures[TEX_TEST]},	shaderPrograms[SP_BPTEXTURED], materials[MAT_BPTEXTURED]);
	models[MDL_SPHERE_AMB] =new Model(sphere, sizeof(sphere),  		L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_AMBINSTANCED], materials[MAT_DIFFUSE]);
	models[MDL_SPHERE_LAM]=	new Model(sphere, sizeof(sphere), 		L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_LAMINSTANCED],materials[MAT_DIFFUSE]); 
	models[MDL_SPHERE_PH]=	new Model(sphere, sizeof(sphere), 		L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_PHINSTANCED], materials[MAT_PHONG]); 
	models[MDL_SPHERE] = 	new Model(sphere, sizeof(sphere),  		L_3COORD3NORMAL, 	{}, 					shaderPrograms[SP_BPINSTANCED], materials[MAT_BLINNPHONG]);
	models[MDL_EARTH] = 	new Model(earth, sizeof(earth), 		L_3COORD3NORMAL3VERTCOLOR,{}, 				shaderPrograms[SP_BLINNPHONG]); 
	models[MDL_SUN] = 		new Model(sun, sizeof(sun), 			L_3COORD3NORMAL3VERTCOLOR,{}, 				shaderPrograms[SP_AMBIENT], materials[MAT_FULLBRIGHT_VERTCOLORED]);
	models[MDL_MOON] = 		new Model(moon, sizeof(moon), 			L_3COORD3NORMAL3VERTCOLOR,{}, 				shaderPrograms[SP_BLINNPHONG], materials[MAT_FULLBRIGHT_VERTCOLORED]);
	models[MDL_CLOCK] = 	new Model(clockModel,sizeof(clockModel),L_3COORD3NORMAL3VERTCOLOR,{}, 				shaderPrograms[SP_CLOCK]);
	models[MDL_DINO] = 		new Model(dino, sizeof(dino), 			L_3COORD3NORMAL3VERTCOLOR, {}, 				shaderPrograms[SP_BLINNPHONG]);
	models[MDL_DINO_TEX] = 	new Model(dinoTex, sizeof(dinoTex), 	L_3COORD3NORMAL2UV, {textures[TEX_DINO_ALBEDO]},		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_SUZY_FLAT] = new Model(suziFlat, sizeof(suziFlat), 	L_3COORD3NORMAL, 	{}, 								shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]); 
	models[MDL_SUZY_SMOOTH]=new Model(suziSmooth,sizeof(suziSmooth),L_3COORD3NORMAL, 	{}, 								shaderPrograms[SP_BPINSTANCED]);
	models[MDL_SHREK] = 	new Model(shrek, sizeof(shrek), 		L_3COORD3NORMAL2UV, {textures[TEX_SHREK_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_FIONA] = 	new Model(fiona, sizeof(fiona), 		L_3COORD3NORMAL2UV, {textures[TEX_FIONA_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_TOILET] = 	new Model(toilet, sizeof(toilet), 		L_3COORD3NORMAL2UV, {textures[TEX_TOILET_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_JOOMBA] = 	new Model(joomba, sizeof(joomba), 		L_3COORD3NORMAL2UV, {textures[TEX_JOOMBA_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_SKYBOX] = 	new Model(unitCube, sizeof(unitCube), 	L_3COORD, 			{textures[TEX_SKYBOX]}, 			shaderPrograms[SP_SKYBOX]);
	models[MDL_SKYBOX_NIGHT]=new Model(unitCube, sizeof(unitCube), 	L_3COORD, 			{textures[TEX_SKYBOX_NIGHT]}, 		shaderPrograms[SP_SKYBOX]);
	models[MDL_CLASSROOM] = new Model(classroom, sizeof(classroom), L_3COORD3NORMAL2UV, {textures[TEX_CLASSROOM_ALBEDO]},	shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_WHITEBOARD]= new Model(whiteboard,sizeof(whiteboard),L_3COORD3NORMAL2UV, {textures[TEX_WHITEBOARD_ALBEDO]},	shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_DOOR] = 		new Model(SM_Door, sizeof(SM_Door), 	L_3COORD3NORMAL2UV, {textures[TEX_DOOR_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_DOORFRAME] = new Model(SM_DoorFrame,sizeof(SM_DoorFrame),L_3COORD3NORMAL2UV, {textures[TEX_DOOR_ALBEDO]}, 	shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
	models[MDL_TERRAIN] = 	new Model(terrain, sizeof(terrain), 	L_3COORD3NORMAL2UV, {textures[TEX_GRASS_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);	
	models[MDL_TRACK] = 	new Model(plainTex, sizeof(plainTex), 	L_3COORD3NORMAL2UV, {textures[TEX_TRACK_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);	
	models[MDL_CAR] = 		new Model(car, sizeof(car), 			L_3COORD3NORMAL2UV, {textures[TEX_CAR_ALBEDO]}, 		shaderPrograms[SP_BPINSTANCED], materials[MAT_BPTEXTURED]);
}

const char* Application::modelNames[] =
{
	"MDL_TRIANGLE",
    "MDL_TREE",
	"MDL_LOGIN",
	"MDL_BUSHES",
	"MDL_PLAIN",
    "MDL_PLAIN_TEX",
	"MDL_SPHERE_AMB",
	"MDL_SPHERE_LAM",
	"MDL_SPHERE_PH",
	"MDL_SPHERE (BP)",
    "MDL_EARTH",
    "MDL_SUN",
    "MDL_MOON",
    "MDL_CLOCK",
    "MDL_DINO",
    "MDL_DINO_TEX",
    "MDL_SUZY_FLAT",
    "MDL_SUZY_SMOOTH",
    "MDL_SHREK",
    "MDL_FIONA",
    "MDL_TOILET",
    "MDL_SKYBOX",
	"MDL_SKYBOX_NIGHT",
    "MDL_CLASSROOM",
    "MDL_WHITEBOARD",
    "MDL_DOOR",
    "MDL_DOORFRAME",
    "MDL_JOOMBA",
	"MDL_CAR",
    "MDL_TERRAIN",
	"MDL_TRACK",
};

void Application::LoadObjects()  
{
	//======== special transforms ===========
	controlledTransform = new Transform(vec3(0,0,0), vec3(0,0,0), vec3(1));
	//controlledTransform->Scale(vec3(0.1));
	//.Rotate(vec3(-45,0,0));   
	/*
	controlledTransform->onChange.Subscribe(
		[](Transform* t)
		{
			logger.Info("ct pos: [%f, %f, %f]", t->GetPos().x, t->GetPos().y, t->GetPos().z); 
		}
	);
	*/
	//========== objects =============

	for(int i=0; i<5; i++) 
		scenes.push_back(new Scene());
	this->rootScene = scenes[3];
	
	scenes[0]->AddObject(new DrawableObject(models[MDL_LOGIN], DynamicTransform(DT_LINEAR_ROTATE, Transform(vec3(4,1,0)),vec3(0,0,0),72)));

	for(float i=0; i<30; i++) 
		scenes[0]->AddObject(new DrawableObject(models[MDL_TREE], Transform(vec3(rand()%200/10.0f-10, 0 ,rand()%200/10.0f-10), vec3(0,rand()%360,0), vec3(2))));
	for(float i=0; i<70; i++)
		scenes[0]->AddObject(new DrawableObject(models[MDL_BUSHES], Transform(vec3(rand()%200/10.0f-10, 0  ,rand()%200/10.0f-10), vec3(0,rand()%360, 0), vec3(3))));

	scenes[0]->AddObject(new DrawableObject(models[MDL_PLAIN], Transform(vec3(0), vec3(0), vec3(100,1,100))));

	scenes[0]->AddObject(new DrawableObject(models[MDL_CLOCK], Transform(vec3(1,1,1), vec3(45,45,45), vec3(0.5))));
	scenes[0]->AddObject(new DrawableObject(models[MDL_SUN], controlledTransform));
	//scenes[0]->AddObject(new DrawableObject(models[MDL_SPHERE], shaderPrograms[SP_FULLMATSNORMAL], Transform(vec3(10,0,0))));
	//scenes[0]->AddObject(new DrawableObject(models[MDL_SPHERE], shaderPrograms[SP_FULLMATSNORMAL], Transform(vec3(0,10,0))));
	//scenes[0]->AddObject(new DrawableObject(models[MDL_SPHERE], shaderPrograms[SP_FULLMATSNORMAL], Transform(vec3(0,0,10))));
	scenes[0]->AddObject(new DrawableObject(models[MDL_DINO], Transform(vec3(6,-3,5),vec3(0,80,0), vec3(8)) ));
//===============================
	auto sc1Sun = new DrawableObject(models[MDL_SUN], controlledTransform);
	scenes[1]->AddObject(sc1Sun);

	auto sunLight = new Light(vec3(0),vec3(0), LIGHT_POINT, vec3(0.5,0.5, 0.0001));
	sunLight->BindToTransformable(sc1Sun->transform);
	scenes[1]->AddLight(sunLight);

	scenes[1]->AddObject(new DrawableObject(models[MDL_SPHERE], Transform(vec3(2,0,0), vec3(0,180,0)))); //right
	scenes[1]->AddObject(new DrawableObject(models[MDL_SPHERE_PH], Transform(vec3(-2,0,0), vec3(0,180,0)))); //left
	scenes[1]->AddObject(new DrawableObject(models[MDL_SPHERE_LAM], Transform(vec3(0,2,0), vec3(0,90,0)))); //up
	scenes[1]->AddObject(new DrawableObject(models[MDL_SPHERE_AMB], Transform(vec3(0,-2,0), vec3(0,180,0)))); //down

	/*
	DrawableObject *planets = new DrawableObject(models[MDL_SUN], shaderPrograms[SP_AMBIENT], DynamicTransform(DT_LINEAR_ROTATE,Transform(vec3(0,0,0), vec3(-45,0,0), vec3(0.5)), vec3(0,0.1,0), 3600), materials[MAT_FULLBRIGHT_TEXTURED], std::vector<DrawableObject*> 
	{ 
		new DrawableObject(models[MDL_EARTH], shaderPrograms[SP_BLINNPHONG], DynamicTransform(DT_LINEAR_ROTATE,Transform(vec3(7,0,0), vec3(0), vec3(0.3)), vec3(0,0.2,0), 3600/2), materials[MAT_BLINNPHONG], std::vector<DrawableObject*> 
		{
			new DrawableObject(models[MDL_MOON], shaderPrograms[SP_BLINNPHONG], DynamicTransform(DT_LINEAR_ROTATE,Transform(vec3(7,0,0), vec3(0), vec3(0.3)), vec3(0,0.1,0), 3600),  materials[MAT_BLINNPHONG])
		}),
		new DrawableObject(nullptr, shaderPrograms[SP_BLINNPHONG], DynamicTransform(DT_LINEAR_ROTATE, Transform(vec3(3,0,0)),vec3(0.1,0,0),3600), materials[MAT_BLINNPHONG],
		{
			new DrawableObject(models[MDL_DINO], shaderPrograms[SP_BLINNPHONG], DynamicTransform(DT_LINEAR_ROTATE,Transform(), vec3(0,1,0), 360), materials[MAT_BPATTENUATION])
		})
	});
	*/
	//scenes[2]->AddObject(new DrawableObject(models[MDL_SUN], shaderPrograms[SP_AMBIENT], controlledTransform, materials[MAT_FULLBRIGHT_VERTCOLORED]));
	//scenes[2]->AddObject(new DrawableObject(models[MDL_PLAIN_TEX], shaderPrograms[SP_BPTEXTURED], Transform(vec3(0,-1,0)),  materials[MAT_BPTEXTURED], std::vector<AbstractTexture*>{textures[TEX_TEST]} ));
	//scenes[2]->AddObject(new DrawableObject(models[MDL_TOILET], shaderPrograms[SP_BPTEXTURED], Transform(vec3(0,0,3)), materials[MAT_BPTEXTURED] ));
	
	//===============================

	scenes[3]->AddObject(new DrawableObject(models[MDL_SHREK], Transform(vec3(-1,0,1)) ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_FIONA], Transform(vec3(4,0,2)) ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_TERRAIN], Transform(vec3(0,0,0)) ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_CLASSROOM], Transform(vec3(0,0,0)) ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_DOOR], Transform(vec3(-2.5,0,7.5))  ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_DOORFRAME], Transform(vec3(-2.5,0,7.5)) ));
	scenes[3]->AddObject(new DrawableObject(nullptr, DynamicTransform(DT_LINEAR_ROTATE, Transform(vec3(0,0,4)), vec3(0,1,0), 360),{
		new DrawableObject(models[MDL_JOOMBA], Transform(vec3(0,0,2),vec3(0,90,0),vec3(0.1)) )
	}));
	scenes[3]->AddObject(new DrawableObject(models[MDL_WHITEBOARD], Transform(vec3(-3.8,0.1,3)) ));
	scenes[3]->AddObject(new DrawableObject(models[MDL_LOGIN], DynamicTransform(DT_LINEAR_ROTATE, Transform(vec3(4,2,0),vec3(0), vec3(0.1)),vec3(0,0.5,0),360*2) ));

	scenes[3]->SetSkybox(new DrawableObject(models[MDL_SKYBOX_NIGHT], Transform() ));

	Input::flashlight = new Light(vec3(1,0.6,0.1), vec3(0), LIGHT_SPOT, vec3(1,1,1), Light::DefaultAttenuation()*0.2f, 30.0f, false);
	Input::flashlight->BindToTransformable(cam);
	scenes[3]->AddLight(Input::flashlight);

	for(int i=0; i<10; i++)
	{
		DrawableObject *firefly = new DrawableObject(models[MDL_SUN], DynamicTransform(DT_LINEAR_WANDER, Transform(vec3((rand()%400)/10.0f-20, 4 ,(rand()%400)/10.0f-20), vec3(0), vec3(0.1)),vec3(10,5,10), 0.05)
		, {});
		firefly->transform->onChange.Subscribe([](Transform* t)
		{
			auto p = t->GetPos();
			if(glm::length(p) > 100.0f)
				t->SetPos(vec3(0,0,0));
		});

		scenes[3]->AddObject(firefly);

		auto fireflight = new Light(vec3(0),vec3(0), LIGHT_POINT, vec3(0.5,0.5, 0.0001));
		fireflight->BindToTransformable(firefly->transform);
		scenes[3]->AddLight(fireflight);
	}
	
	for(float i=0; i<30; i++) 
		scenes[3]->AddObject(new DrawableObject(models[MDL_TREE], Transform(vec3(rand()%400/10.0f-20, 0 ,rand()%400/10.0f-20), vec3(0,rand()%360,0), vec3(2)), {}, scenes[3]));

	/*
	DrawableObject *DirLightObj = new DrawableObject(models[MDL_MOON], Transform(vec3(0, 200, -200), vec3(45,0,0),vec3(10)) );
	const float inverseSunSpeed = 6; //temp,   higher == slower
	scenes[3]->AddObject(new DrawableObject(nullptr, DynamicTransform(DT_LINEAR_ROTATE, Transform(),vec3(0,1 / inverseSunSpeed,0),360*inverseSunSpeed),{
		DirLightObj
	}));

	Light *dirLight = new Light(vec3(0), vec3(0,45,0), LIGHT_DIRECTIONAL, vec3(0.1, 0.2, 0.2));
	scenes[3]->AddLight(dirLight);
	//dirLight->BindToTransformable(DirLightObj->transform);
	*/

	scenes[3]->AddObject(new DrawableObject(models[MDL_JOOMBA], controlledTransform ));

	Light *spotLight = new Light(vec3(10,1,0), vec3(0), LIGHT_SPOT, vec3(1,1,1), Light::DefaultAttenuation()*0.2f);
	spotLight->BindToTransformable(controlledTransform);
	scenes[3]->AddLight(spotLight);
	//scenes[3]->AddObject(new DrawableObject(models[MDL_JOOMBA], Transform(spotLight->Pos)));
	controlledTransform->onChange.Call(controlledTransform);

	//=====================
	scenes[4]->AddObject(new DrawableObject(models[MDL_CAR], controlledTransform ));
	scenes[4]->AddObject(new DrawableObject(models[MDL_TERRAIN], Transform(vec3(0,-0.5,0)) ));
	scenes[4]->AddObject(new DrawableObject(models[MDL_TRACK], Transform(vec3(-10,0,0), vec3(0), vec3(40)) ));
	scenes[4]->AddLight(new Light(vec3(0), vec3(1,1,0), LIGHT_DIRECTIONAL, vec3(1,1,1)));
	
	scenes[4]->SetSkybox(new DrawableObject(models[MDL_SKYBOX], Transform() ));

	for(float i=0; i<20; i++)  
		scenes[4]->AddObject(new DrawableObject(models[MDL_TREE], Transform(vec3((rand()%400/10.0f-20), 0 ,(rand()%400/10.0f-20)), vec3(0,rand()%360,0), vec3(2)), {}, scenes[4]));
}	

void Application::LoadInstancesOfScene(Scene* scene)
{
	for(auto i : scene->instances)
	{
		i.first->shaderProgram->SetInstanceTransforms(i.second, i.first);
	}
}

void Application::CurrentSceneCheck()
{
	if(lastScene != rootScene)
	{
		if(lastScene)
			lastScene->UnloadLights(shaderPrograms);

		lastScene = rootScene;

		rootScene->LoadLights(shaderPrograms);
	
		LoadInstancesOfScene(rootScene);
	}
}

void Application::RunLoop()
{ 
	int frameCount = 0;
	float lastFrame = glfwGetTime();
	float fpsCounterTimer = 0;

	while (!glfwWindowShouldClose(this->window)) 
	{
		logger.ResetPerFrameCounters();
 
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;  

		DynamicTransform::UpdateDynamicTransforms(deltaTime);
		AbstractMove::StepAll();

		input.processKeyInputs();

		CurrentSceneCheck();
		
		rootScene->UpdateLights(shaderPrograms);

		DrawableObject::ClearActiveShader();

		// Clear color and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		rootScene->DrawSkybox();
		glClear(GL_DEPTH_BUFFER_BIT);


        if(callback_preDraw)
            callback_preDraw();

        if(rootScene)
            rootScene->DrawObjects(); //recursive
         
        if(callback_postDraw) 
            callback_postDraw(); 

		// Display the rendered frame and process events
		glfwSwapBuffers(this->window);

		glfwPollEvents();

        // FPS counter
        frameCount++;
        
		//once per second
        if ((fpsCounterTimer += deltaTime) >= 1 )
        {
			fpsCounterTimer = 0;
            printf("FPS: %d\n", frameCount);
			logger.PrintCounters();
			frameCount = 0;
        }
	}

	glfwDestroyWindow(this->window);
	glfwTerminate();
	exit(EXIT_SUCCESS);
}

vec3 Application::Unproject(vec3 pos)
{
	glm::vec2 aspRat = cam->GetAspectRatio();
	return glm::unProject(pos, cam->getView(), cam->getProjection(), glm::vec4(0,0,aspRat.x, aspRat.y));
}

int Application::AddObjectExternally(int modelIdx, Transform t )
{
	int id = this->rootScene->GetNextAvailableId();
	this->rootScene->AddObject(new DrawableObject(models[modelIdx], t), id);
	return id;
}

void Application::RemoveObjectExternally(int objectId)
{
	this->rootScene->DeleteObject(objectId);
}

DrawableObject* Application::GetObjectExternally(int objectId)
{
	return this->rootScene->GetObject(objectId);
}