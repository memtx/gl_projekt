#include "Input.h"

Application app;

InterractionMode Input::interractionMode = IM_POINT_SELECT;
CircularBuffer<vec3> Input::clickedPoints = CircularBuffer<vec3>(10);

vec2 Input::prevCursor = vec2(-1);
float Input::sensitivity = 0.05;
int Input::modelIdx = MDL_JOOMBA;
int Input::selectedObjId = -1;
Light *Input::flashlight = nullptr;

bool Input::IsKeyPressed(int GLFWKEY)
{
	return glfwGetKey(app.window, GLFWKEY);
}

void Input::processKeyInputs() //every frame, checks if held
{
	if(IsKeyPressed(GLFW_KEY_ESCAPE))
		glfwSetWindowShouldClose(app.window, GL_TRUE);

	if(IsKeyPressed(GLFW_KEY_A))
		app.cam->Move(vec3(-1,0,0));
	
	if(IsKeyPressed(GLFW_KEY_D))
		app.cam->Move(vec3(1,0,0));

	if(IsKeyPressed(GLFW_KEY_W))
		app.cam->Move(vec3(0,0,1));

	if(IsKeyPressed(GLFW_KEY_S))
		app.cam->Move(vec3(0,0,-1));
		
	if(IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
		app.cam->Move(vec3(0,-1,0));

	if(IsKeyPressed(GLFW_KEY_SPACE))
		app.cam->Move(vec3(0,1,0));
		//==============================
	if(IsKeyPressed(GLFW_KEY_I))
		app.controlledTransform->Translate(vec3(0,0,-0.1));
	
	if(IsKeyPressed(GLFW_KEY_K))
		app.controlledTransform->Translate(vec3(0,0,0.1));
	
	if(IsKeyPressed(GLFW_KEY_J))
		app.controlledTransform->Translate(vec3(0.1,0,0));
	
	if(IsKeyPressed(GLFW_KEY_L))
		app.controlledTransform->Translate(vec3(-0.1,0,0));

	if(IsKeyPressed(GLFW_KEY_Y))
		app.controlledTransform->Translate(vec3(0,0.1,0));
	
	if(IsKeyPressed(GLFW_KEY_H))
		app.controlledTransform->Translate(vec3(0,-0.1,0));

	if(IsKeyPressed(GLFW_KEY_U))
		app.controlledTransform->Rotate(vec3(0,-0.7,0));
		
	if(IsKeyPressed(GLFW_KEY_O))
		app.controlledTransform->Rotate(vec3(0,0.7,0));
		
	if(IsKeyPressed(GLFW_KEY_N))
		app.controlledTransform->Scale(vec3(1.1));
		
	if(IsKeyPressed(GLFW_KEY_M))
		app.controlledTransform->Scale(vec3(1/1.1));

		//==========================
}

void Input::keypress_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{

	printf("key_callback [%c (%d),%d,%d,%d] \n", key, key, scancode, action, mods);
	
	if(IsKeyPressed(GLFW_KEY_F))
	{
		if(flashlight)
		{
			flashlight->Active = !flashlight->Active;
			flashlight->changed = true;
		}
		printf("light toggled\n");
	}

	//============

	if(IsKeyPressed(GLFW_KEY_KP_ADD))
	{
		app.globalLightIntensity *= 1.1;
		app.SetGlobalLightIntensity(app.globalLightIntensity);
		//app.SetAttenuationMultiplier(app.globalLightIntensity);

		logger.Info("light increased (%f)", app.globalLightIntensity);
		//printf("light increased\n");
	}

	if(IsKeyPressed(GLFW_KEY_KP_SUBTRACT))
	{
		app.globalLightIntensity *= 1/1.1;
		//app.SetAttenuationMultiplier(app.globalLightIntensity);
		app.SetGlobalLightIntensity(app.globalLightIntensity);
		
		logger.Info("light lowered (%f)", app.globalLightIntensity);
	}

	//============

	if(IsKeyPressed(GLFW_KEY_1))
	{
		app.rootScene = app.scenes[0];
		printf("scene changed to first\n");
	}

	if(IsKeyPressed(GLFW_KEY_2))
	{
		app.rootScene = app.scenes[1];
		printf("scene changed to second\n");
	}

	if(IsKeyPressed(GLFW_KEY_3))
	{
		app.rootScene = app.scenes[2];
		printf("scene changed to third\n");
	}

	if(IsKeyPressed(GLFW_KEY_4))
	{
		app.rootScene = app.scenes[3];
		printf("scene changed to fourth\n");
	}

	if(IsKeyPressed(GLFW_KEY_5))
	{
		app.rootScene = app.scenes[4];
		printf("scene changed to fifth\n");
	}

	//========================

	if(IsKeyPressed(GLFW_KEY_KP_7))
	{
		Input::modelIdx++;
		if(Input::modelIdx >= AppModels::MDL_COUNT)
			Input::modelIdx = 0;

		
		logger.Info("model placement index: %d (%s)", Input::modelIdx, Application::modelNames[Input::modelIdx]);
	}

	if(IsKeyPressed(GLFW_KEY_KP_8))
	{
		Input::modelIdx--;
		if(Input::modelIdx < 0)
			Input::modelIdx = AppModels::MDL_COUNT-1;
	
		logger.Info("model placement index: %d (%s)", Input::modelIdx, Application::modelNames[Input::modelIdx]);
	}
	//========
	if(IsKeyPressed(GLFW_KEY_KP_9))
	{
		Input::interractionMode = IM_POINT_SELECT;
		logger.Info("Mode: SELECT");
	}

	if(IsKeyPressed(GLFW_KEY_KP_6))
	{
		Input::interractionMode = IM_OBJECT_ADD;
		logger.Info("Mode: ADD");
	}

	if(IsKeyPressed(GLFW_KEY_KP_3))
	{
		Input::interractionMode = IM_OBJECT_DELETE;
		logger.Info("Mode: DELETE");
	}
	
	if(IsKeyPressed(GLFW_KEY_KP_5))
	{
		Input::interractionMode = IM_SELECTED_MOVE;
		logger.Info("Mode: MOVE");
	}

	if(IsKeyPressed(GLFW_KEY_KP_4))
	{
		Input::interractionMode = IM_CONSTRUCT_BEZIER;
		logger.Info("Mode: CONSTRUCT BEZIER");
	}

	if(IsKeyPressed(GLFW_KEY_KP_1))
	{
		Input::interractionMode = IM_CONSTRUCT_SPLINE;
		logger.Info("Mode: CONSTRUCT SPLINE");
	}

}

void Input::button_callback(GLFWwindow *window, int button, int action, int mode){
	double x, y;
	glfwGetCursorPos(window, &x, &y);
	double reversedY = app.cam->GetAspectRatio().y - y;

	if (action == GLFW_PRESS)
	{
		RGBA color;
		float depth;
		int objectID;

		glReadPixels (x , reversedY, 1 ,1 , GL_RGBA, GL_UNSIGNED_BYTE ,&color);
		glReadPixels (x , reversedY, 1 ,1 , GL_DEPTH_COMPONENT , GL_FLOAT ,&depth);
		glReadPixels (x , reversedY, 1 ,1 , GL_STENCIL_INDEX, GL_UNSIGNED_INT ,&objectID);
		
		printf("button_callback [%d,%d,%d]\n", button, action, mode);
		
		static std::vector<vec3> splinePts = std::vector<vec3>();
		static DrawableObject *splineObj = nullptr;
		static std::vector<int> splineIndicatorIds = std::vector<int>();

		if(button == GLFW_MOUSE_BUTTON_LEFT)
		{

			vec3 coords = app.Unproject(vec3(x,reversedY,depth));	
			logger.Info("RGBA: %d/%d/%d/(%d) | depth: %f | obj id: %d | pos: %.3f/%.3f/%.3f", color.r, color.g, color.b,color.a, depth, objectID, coords.x, coords.y, coords.z);
					
			switch(Input::interractionMode)
			{
				case InterractionMode::IM_POINT_SELECT:
				{
					selectedObjId = objectID;
					clickedPoints.Add(coords);
					logger.Info("Saved a point of object #%d (%.3f,%.3f,%.3f)", selectedObjId, coords.x, coords.y, coords.z);
					
					//std::vector<vec3> pts = clickedPoints.GetLatest(2);
					//logger.Info("last 2 points: (%.3f,%.3f,%.3f), (%.3f,%.3f,%.3f)", pts[0].x, pts[0].y, pts[0].z, pts[1].x,pts[1].y, pts[1].z);
					break;
				}
				case InterractionMode::IM_OBJECT_ADD:
				{
					app.AddObjectExternally(modelIdx, Transform(coords) );

					logger.Info("RGBA: %d/%d/%d/(%d) | depth: %f | obj id: %d | pos: %.3f/%.3f/%.3f", color.r, color.g, color.b,color.a, depth, objectID, coords.x, coords.y, coords.z);
					break;
				}
				
				case InterractionMode::IM_OBJECT_DELETE:
				{
					app.RemoveObjectExternally(objectID);
					break;
				}
				case InterractionMode::IM_SELECTED_MOVE:
				{
					DrawableObject* obj = app.GetObjectExternally(selectedObjId);
					obj->transform->AddMove(new LineMove(obj->transform, obj->transform->GetMoveDestination(), Transform(coords), 0.01f));
					break;
				}
				case InterractionMode::IM_CONSTRUCT_BEZIER:
				{
					static std::vector<vec3> bezierPts = std::vector<vec3>();
					static DrawableObject *bezierObj = nullptr;
					static std::vector<int> bezierIndicatorIds = std::vector<int>();

					switch(bezierPts.size())
					{
						case 0:
							bezierIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SPHERE, Transform(coords, vec3(0), vec3(0.1))));
							bezierObj = app.GetObjectExternally(objectID);
							bezierPts.push_back(bezierObj->transform->GetMoveDestination().GetPos());
							break;
						default:
							bezierIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SPHERE, Transform(coords, vec3(0), vec3(0.1))));
							bezierPts.push_back(coords);
							break;
						case 3:
							for(auto id : bezierIndicatorIds)
							{
								app.RemoveObjectExternally(id);
							}
							bezierIndicatorIds.clear();

							bezierPts.push_back(coords);
						 	bezierObj->transform->AddMove(new BezierMove(bezierObj->transform, bezierPts, 0.01));
							bezierPts.clear();
							break;

					}
					break;
				}	
				case InterractionMode::IM_CONSTRUCT_SPLINE:
				{

					int processedSize = splinePts.size() == 0 ? -1 : (splinePts.size() % 3);
					if(splinePts.size() > 3)
						processedSize = (splinePts.size()-3) % 3;

					switch(processedSize)
					{
						case -1: //first point
							splineIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SUN, Transform(coords, vec3(0), vec3(0.1))));
							splineObj = app.GetObjectExternally(objectID);
							splinePts.push_back(splineObj->transform->GetMoveDestination().GetPos());
							break;
						default:
							splineIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SPHERE, Transform(coords, vec3(0), vec3(0.1))));
							splinePts.push_back(coords);
							break;
						case 0: //each bezier end
							splineIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SUN, Transform(coords, vec3(0), vec3(0.1))));
							splinePts.push_back(coords);
							
							//mirror previous point so the line is continuous
							vec3 prevPnt = splinePts[splinePts.size()-2];
							vec3 nextPnt = coords + (coords - prevPnt);
							splineIndicatorIds.push_back(app.AddObjectExternally(AppModels::MDL_SPHERE, Transform(nextPnt, vec3(0), vec3(0.1))));
							splinePts.push_back(nextPnt);
							break;
					}
					break;
				}
						
			}
		}
		if(button == GLFW_MOUSE_BUTTON_MIDDLE)
		{
			switch(Input::interractionMode)
			{
				case InterractionMode::IM_CONSTRUCT_SPLINE:
				{
					for(auto id : splineIndicatorIds)
					{
						app.RemoveObjectExternally(id);
					}
					
					if(splinePts.size() < 4)
					{
						logger.Warn("not enough points for spline, clearing instead");
						splinePts.clear();
						splineIndicatorIds.clear();	
						return;
					}

					while((splinePts.size()-4) % 3 > 0)
						splinePts.pop_back(); //the reflected spline continuations are added automatically, this clears them, along with any unfinished curves
					
					splineObj->transform->AddMove(new SplineMove(splineObj->transform, splinePts, 0.01f));
					splinePts.clear();
					splineIndicatorIds.clear();
					break;
				}
			}
		}
	}
	else
	{
	
	}
}  

void Input::scroll_callback(GLFWwindow *window, double offsetx, double offsety)
{
	app.cam->SetFov(app.cam->GetFov()+offsety);
}

void Input::resize_callback(GLFWwindow *window, int width, int height)
{
	app.cam->SetAspectRatio(width, height);
	glViewport(0,0,width, height);
}

void Input::cursor_callback(GLFWwindow *window, double x, double y)
{
	if(prevCursor == vec2(-1))
		prevCursor = vec2(x,-y);

	if(glfwGetMouseButton(app.window, GLFW_MOUSE_BUTTON_2))
		app.cam->AddRot((vec2(x,-y) - prevCursor)*sensitivity);



	prevCursor = vec2(x,-y);
}
