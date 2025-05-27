// Application.h
#ifndef APPLICATION_H
#define APPLICATION_H

#include <glad/glad.h> // inside application.cpp include glad before glfw
#include <GLFW/glfw3.h>

#include "camera.h"

// Abstract base class for OpenGL applications
class Application
{
public:
	Application(int width = 800, int height = 600, const char *title = "LearnOpenGL");
	virtual ~Application();

	// init window and OpenGL
	bool init();

	// game loop
	void run();
	// called per frame
	virtual void tickOneFrame(float delta_time);

protected:
	GLFWwindow *m_window; // glfw window pointer
	const char *m_title;  // window title
	int m_screen_width;	  // screen width
	int m_screen_height;  // screen height
	Camera m_camera;	  // main camera

	// methods to be customized
	// called after init
	virtual void onStart() {}

	// logical update per frame
	virtual void tickUpdate(float deltaTime) {}

	// render per frame
	virtual void tickRender() {}

	// input callbacks
	// process keyboard and mouse input
	virtual void processKeyInput();
	virtual void onKey(int key, int action) {}
	virtual void onCursorPos(float xpos, float ypos) {}
	virtual void onScroll(float xoffset, float yoffset) {}
	virtual void onResize(int width, int height) {}

private:
	// callback for glfw
	static void FramebufferSizeCallback(GLFWwindow *window, int width, int height);
	static void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
	static void CursorPosCallback(GLFWwindow *window, double xposIn, double yposIn);
	static void ScrollCallback(GLFWwindow *window, double xoffset, double yoffset);
};

#endif // APPLICATION_H