// Application.h
#ifndef APPLICATION_H
#define APPLICATION_H

#include <glad/glad.h> // inside application.cpp include glad before glfw
#include <GLFW/glfw3.h>

#include "camera.h"
#include "inputsystem.h"

// Abstract base class for OpenGL applications
class Application
{
public:
	Application(
		int width, int height, const char *title,
		const glm::vec3 &camera_pos = glm::vec3(0.0f, 0.0f, -3.0f));
	virtual ~Application();

	// init window and OpenGL
	bool init();

	// game loop
	void run();
	// called per frame
	virtual void tickOneFrame(float delta_time);

protected:
	GLFWwindow *m_window{nullptr};		// glfw window pointer
	const char *m_title{"LearnOpenGL"}; // window title
	int m_screen_width{800};			// screen width
	int m_screen_height{600};			// screen height
	Camera m_camera;					// main camera
	InputSystem m_input;				// mouse and key input

	// methods to be customized
	// called after init
	virtual void onStart() {}

	// logical update per frame
	virtual void tickUpdate(float deltaTime)
	{
		m_camera.processInput(
			deltaTime, m_input.getInputState());
	}

	// render per frame
	virtual void tickRender() {}

	// input callbacks
	// process keyboard and mouse input
	virtual void processKeyInput();
	virtual void onKey(int key, int action)
	{
		m_input.onKey(key, action);
	}
	virtual void onCursorPos(float xpos, float ypos)
	{
		m_input.onCursorPos(xpos, ypos);
	}
	virtual void onMouseButton(int button, int action, int mod, float xpos, float ypos)
	{
		m_input.onMouseButton(button, action, mod, xpos, ypos);
	}
	virtual void onScroll(float xoffset, float yoffset)
	{
		m_input.onScroll(xoffset, yoffset);
	}
	virtual void onResize(int width, int height)
	{
		m_screen_width = width;
		m_screen_height = height;
		m_camera.setScreenSize((float)width, (float)height);
	}

private:
	// callback for glfw
	static void FramebufferSizeCallback(GLFWwindow *window, int width, int height);
	static void KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
	static void CursorPosCallback(GLFWwindow *window, double xposIn, double yposIn);
	static void MouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
	static void ScrollCallback(GLFWwindow *window, double xoffset, double yoffset);
};

#endif // APPLICATION_H