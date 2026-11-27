#pragma once

#include "Application.h"
#include "CircularBuffer.h"
#include "LineMove.h"
#include "BezierMove.h"
#include "SplineMove.h"
#include "Light.h"

class Application;
class Light;

struct RGBA
{
	unsigned char r;
	unsigned char g;
	unsigned char b;
	unsigned char a;
};

enum InterractionMode
{
	IM_POINT_SELECT,
	IM_OBJECT_DELETE,
	IM_OBJECT_ADD,
    IM_SELECTED_MOVE,
    IM_CONSTRUCT_BEZIER,
    IM_CONSTRUCT_SPLINE,
};

typedef glm::vec2 vec2;
typedef glm::vec3 vec3;

extern class Input
{
private:
    static vec2 prevCursor;

public:
    static float sensitivity;
    static int modelIdx;
    static int selectedObjId;
    static InterractionMode interractionMode;
    static CircularBuffer<vec3> clickedPoints;
    static Light *flashlight;

    static void processKeyInputs();
    static bool IsKeyPressed(int GLFWKEY);

    static void keypress_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void button_callback(GLFWwindow* window, int button, int action, int mode);
    static void cursor_callback(GLFWwindow* window, double x, double y);
    static void scroll_callback(GLFWwindow* window, double offsetx, double offsety);
    static void resize_callback(GLFWwindow* window, int width, int height);

} input; 