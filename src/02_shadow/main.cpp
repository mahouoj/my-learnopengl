
#include "learnopengl/application.h"
#include "learnopengl/primitive.h"
#include "learnopengl/filesystem.h"
#include "learnopengl/shader.h"
#include "learnopengl/texture.h"
#include <glm/gtc/matrix_transform.hpp>

class RenderShadow : public Application
{
public:
	RenderShadow(
		int width = 1600,
		int height = 1200,
		const char *title = "LearnOpenGL - Shadow Mapping")
		: Application{width, height, title, glm::vec3(0.0f, 3.0f, 3.0f)}
	{
		m_camera.lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
	}

protected:
	void onStart() override
	{
		// opengl settings
		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);

		// depth frame buffer
		m_depth_texture = Texture::initTexture(1024, 1024);
		glGenFramebuffers(1, &m_depth_fbo);
		glBindFramebuffer(GL_FRAMEBUFFER, m_depth_fbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_depth_texture, 0);
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// camera pos
		// m_camera.SetPosition(glm::vec3(0.0f, 3.0f, 3.0f));
		m_lightPos = glm::vec3(-2.0f, 4.0f, -1.0f);
		// init vao and vbo
		m_cube.init();
		m_plane.init();
		// init shaders
		// light perspective
		m_shader_light.load("shaders/shadow_mapping_depth.vs", "shaders/shadow_mapping_depth.fs");
		// camera perspective
		m_shader_camera.load("shaders/shadow_mapping.vs", "shaders/shadow_mapping.fs");
		m_shader_camera.use();
		m_shader_camera.setVec3("uLightPos", m_lightPos);
		m_shader_camera.setVec3("uLightColor", glm::vec3(0.3f, 0.3f, 0.3f));

		// init textre
		unsigned int woodTexture = Texture::loadTexture(FileSystem::getPath("resources/textures/wood.png").c_str());

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, woodTexture);
		m_shader_camera.setInt("uDiffuseTexture", 0);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, m_depth_texture);
		m_shader_camera.setInt("uDepthTexture", 1);
	}
	void tickRender() override
	{
		// 0. clear
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// 1. render depth map ----
		// shadow map viewport
		glViewport(0, 0, 1024, 1024);
		// frame buffer
		glBindFramebuffer(GL_FRAMEBUFFER, m_depth_fbo);
		glClear(GL_DEPTH_BUFFER_BIT);
		// cull front (fix shadow acne without peter panning)
		// glCullFace(GL_FRONT);

		m_shader_light.use();
		// light matrix
		float near_plane = 1.0f, far_plane = 7.5f;
		glm::mat4 lightProjectionMat = glm::ortho(-10.0f, 10.0f, -10.0f, 10.0f, near_plane, far_plane);
		glm::mat4 lightViewMat = glm::lookAt(m_lightPos, glm::vec3(0.0f), glm::vec3(0.0, 1.0, 0.0));
		m_shader_light.setMat4("u_projection", lightProjectionMat);
		m_shader_light.setMat4("u_view", lightViewMat);
		// render
		renderScene(m_shader_light);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// 2. render scene ----
		// reset viewport
		glViewport(0, 0, m_screen_width, m_screen_height);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// glCullFace(GL_BACK);

		m_shader_camera.use();
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, m_depth_texture);
		// camera matrix
		m_shader_camera.setMat4("u_projection", m_camera.getProjectionMatrixPerspective());
		m_shader_camera.setMat4("u_view", m_camera.getViewMatrix());
		m_shader_camera.setVec3("uViewPos", m_camera.getPosition());
		m_shader_camera.setMat4("uLightMat", lightProjectionMat * lightViewMat);
		// render
		renderScene(m_shader_camera);
	}

private:
	void renderScene(const Shader &shader)
	{
		// floor
		glm::mat4 model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, -0.5f, 0.0));
		model = glm::scale(model, glm::vec3(10.0f));
		shader.setMat4("u_model", model);
		m_plane.draw();
		// cubes
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 1.5f, 0.0));
		model = glm::scale(model, glm::vec3(0.5f));
		shader.setMat4("u_model", model);
		m_cube.draw();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 1.0));
		model = glm::scale(model, glm::vec3(0.5f));
		shader.setMat4("u_model", model);
		m_cube.draw();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.0f, 0.0f, 2.0));
		model = glm::rotate(model, glm::radians(60.0f), glm::normalize(glm::vec3(1.0, 0.0, 1.0)));
		model = glm::scale(model, glm::vec3(0.25));
		shader.setMat4("u_model", model);
		m_cube.draw();
	}
	CubePrimitive m_cube;
	PlanePrimitive m_plane;
	Shader m_shader_light;
	Shader m_shader_camera;
	glm::vec3 m_lightPos;
	unsigned int m_depth_fbo;
	unsigned int m_depth_texture;
};

int main()
{
	RenderShadow application{};
	application.init();
	application.run();
	return 0;
}