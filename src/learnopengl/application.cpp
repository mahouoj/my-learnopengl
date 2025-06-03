#include <glad/glad.h> // include glad before glfw
#include "learnopengl/application.h"

#include <iostream>

Application::Application(int width, int height, const char *title, const glm::vec3 &camera_pos)
	: m_screen_width(width),
	  m_screen_height(height),
	  m_title(title),
	  m_camera{(float)width, (float)height, 45, 0.01, 100, camera_pos} {}

Application::~Application()
{
	// glfw: terminate, clearing all previously allocated GLFW resources
	glfwTerminate();
}

// glfw window and glad set up
bool Application::init()
{
	// glfw: initialize
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return false;
	}

	// glfw: configure 4.5 Core
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	// glfw window creation
	m_window = glfwCreateWindow(m_screen_width, m_screen_height, m_title, nullptr, nullptr);
	if (!m_window)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return false;
	}
	glfwMakeContextCurrent(m_window);
	// set window user pointer
	glfwSetWindowUserPointer(m_window, static_cast<void *>(this));
	// set resize callback
	glfwSetFramebufferSizeCallback(m_window, FramebufferSizeCallback);
	glfwSetKeyCallback(m_window, KeyCallback);
	glfwSetCursorPosCallback(m_window, CursorPosCallback);
	glfwSetMouseButtonCallback(m_window, MouseButtonCallback);
	glfwSetScrollCallback(m_window, ScrollCallback);

	// glad: load all OpenGl function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		return false;
	}
	// Call user-defined startup logic
	onStart();
	return true;
}

// game loop
void Application::run()
{
	float lastFrame = static_cast<float>(glfwGetTime());

	// Main loop
	while (!glfwWindowShouldClose(m_window))
	{
		// Calculate delta time
		float currentFrame = static_cast<float>(glfwGetTime());
		float deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		tickOneFrame(deltaTime);
	}
}

void Application::tickOneFrame(float deltaTime)
{
	// input processing
	processKeyInput();
	// logic update
	tickUpdate(deltaTime);
	// reset input state
	m_input.tickClear();
	// render
	tickRender();

	// glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
	glfwSwapBuffers(m_window);
	glfwPollEvents();
}

void Application::processKeyInput()
{
	if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(m_window, true);
	}
}

// window resize callback
void Application::FramebufferSizeCallback(GLFWwindow *window, int width, int height)
{
	// Update viewport and notify application
	glViewport(0, 0, width, height);
	// Retrieve the user pointer and call OnResize
	Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
	if (app)
	{
		app->onResize(width, height);
	}
}

// key callback
void Application::KeyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{

	Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
	if (app)
	{
		app->onKey(key, action);
	}
}

// mouse move callback
void Application::CursorPosCallback(GLFWwindow *window, double xposIn, double yposIn)
{
	float xpos = static_cast<float>(xposIn);
	float ypos = static_cast<float>(yposIn);
	// Retrieve the user pointer
	Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
	if (app)
	{
		app->onCursorPos(xpos, ypos);
	}
}

// mouse button callback
void Application::MouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
{
	double xposIn, yposIn;
	glfwGetCursorPos(window, &xposIn, &yposIn);
	// Retrieve the user pointer
	Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
	if (app)
	{
		app->onMouseButton(button, action, mods, static_cast<float>(xposIn), static_cast<float>(yposIn));
	}
}

// scroll callback
void Application::ScrollCallback(GLFWwindow *window, double xoffsetIn, double yoffsetIn)
{
	float xoffset = static_cast<float>(xoffsetIn);
	float yoffset = static_cast<float>(yoffsetIn);
	// Retrieve the user pointer
	Application *app = static_cast<Application *>(glfwGetWindowUserPointer(window));
	if (app)
	{
		app->onScroll(xoffset, yoffset);
	}
}