#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "Circle.hpp"

#include <iostream>
#include <vector>
#include <cmath>
#define _USE_MATH_DEFINES

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
std::vector<float> build_circle(std::vector<float> center, float radius = 1, int triangles = 30, float screen_ratio = 16.0f/9.0f);

int width = 1920;
int height = 1080;
double ratio = (double)width / height;

int main() {

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, "LearnOpenGL", NULL, NULL);
	if (window == NULL) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// build and compile our shader program
	// ------------------------------------
	Shader shaderProgram("shader.vert", "shader.frag");

	// set up vertex data (and buffers) and configure vertex attributes
	// ---------------------------------------------------------------
	const float CIRCLE_RADIUS = 0.2f;
	Circle circle(0.0, 0.0, CIRCLE_RADIUS, 0.9);
	GLCircle glcircle(circle, 0, 70);
	struct {
		float up = 1.0f - CIRCLE_RADIUS;
		float right = 1.0f - CIRCLE_RADIUS * 1.0f/ratio;
		float down = -1.0f + CIRCLE_RADIUS;
		float left = -1.0f + CIRCLE_RADIUS * 1.0f/ratio;
	}const CIRCLE_CENTER_CONSTRAINTS;

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	// render loop
	// -----------
	const double down_force = -0.001;
	const double kick_force = 0.001;
	glcircle.getForceVector().get_x() = kick_force;

	shaderProgram.use();
	while (!glfwWindowShouldClose(window)) {
		glcircle.getForceVector().get_y() += down_force;
		glcircle.step();
		if (glcircle.get_y() < CIRCLE_CENTER_CONSTRAINTS.down) {
			glcircle.turn_y();
			glcircle.get_y() = CIRCLE_CENTER_CONSTRAINTS.down;
		}else if (glcircle.get_y() > CIRCLE_CENTER_CONSTRAINTS.up) {
			glcircle.turn_y();
			glcircle.get_y() = CIRCLE_CENTER_CONSTRAINTS.up;
		}
		if (glcircle.get_x() < CIRCLE_CENTER_CONSTRAINTS.left) {
			glcircle.turn_x();
			glcircle.get_x() = CIRCLE_CENTER_CONSTRAINTS.left;
		}else if (glcircle.get_x() > CIRCLE_CENTER_CONSTRAINTS.right) {
			glcircle.turn_x();
			glcircle.get_x() = CIRCLE_CENTER_CONSTRAINTS.right;
		}

		// rendering commands here
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);	// state-setting function
		glClear(GL_COLOR_BUFFER_BIT);			// state-using function

		//glBindVertexArray(VAO);
		glcircle.bind();

		// GLM test
		glm::mat4 trans1 = glm::mat4(1.0);
		trans1 = glm::translate(trans1, glm::vec3(glcircle.get_x(), glcircle.get_y(), 0.0));
		if (ratio > 1) {
			trans1 = glm::scale(trans1, glm::vec3(1.0f/ratio, 1.0f, 1.0f));
		}
		else {
			trans1 = glm::scale(trans1, glm::vec3(1.0f, ratio, 1.0f));
		}
		unsigned int transformLoc = glGetUniformLocation(shaderProgram.ID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));

		//glDrawArrays(GL_TRIANGLES, 0, circle.size());
		glcircle.draw();

		// check and call events and swap the buffers
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	::width = width;
	::height = height;
	ratio = (double)width / height;
	glViewport(0, 0, width, height);
}
std::vector<float> build_circle(std::vector<float> center, float radius, int triangles, float screen_ratio) {
	if (radius <= 0 || triangles <= 1) return {};
	std::vector<float> result;
	float degreeStep = 360.0f / triangles;
	float degreeCurrent = 0.0f;

	float ratio_coefficient_x = 1.0f;
	float ratio_coefficient_y = 1.0f;
	//if (screen_ratio > 1.0f)
	//	ratio_coefficient_x = 1.0f / screen_ratio;
	//else
	//	ratio_coefficient_y = screen_ratio;

	for (int i = 0; i < triangles; i++) {
		// Inserting first triangle point (simillar in all triangles)
		result.insert(result.end(), center.begin(), center.end());
		// Inserting second triangle point using current angle
		result.insert(
			result.end(), 
			{ 
				sinf(M_PI/180.0 * degreeCurrent) * radius * ratio_coefficient_x, 
				cosf(M_PI/180.0 * degreeCurrent) * radius * ratio_coefficient_y, 
				0.0f 
			}
		);
		degreeCurrent += degreeStep;
		// Inserting third triangle point using incremented angle
		result.insert(
			result.end(), 
			{ 
				sinf(M_PI/180.0 * degreeCurrent) * radius * ratio_coefficient_x, 
				cosf(M_PI/180.0 * degreeCurrent) * radius * ratio_coefficient_y,
				0.0f 
			}
		);
	}

	return result;
}