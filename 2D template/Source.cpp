#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Shader.h"
#include "Circle.hpp"

#include <iostream>
#include <random>
#include <vector>
#include <cmath>
#define _USE_MATH_DEFINES

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

std::vector<GLCircle> build_circles(int number, int polygons);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int width = 1620;
int height = 780;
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
	Circle circle(0.0, 0.0, 0.4, 1.0);
	GLCircle glcircle(circle, 0, 70);
	Circle circle2(-0.5, 0.4, 0.4, 1.0);
	GLCircle glcircle2(circle2, 0, 70);

	glcircle.circle.add_force_vector("gravity", GUtility::Vector(0.0, 2.0));
	glcircle.circle.add_force_vector("right_impulse", GUtility::Vector(0.2, 0.0));
	glcircle.circle.add_delta("gravity", GUtility::Vector(0.0, -6.5));

	glcircle2.circle.add_force_vector("gravity", GUtility::Vector(0.0, 3.0));
	glcircle2.circle.add_force_vector("right_impulse", GUtility::Vector(0.2, 0.0));
	glcircle2.circle.add_delta("gravity", GUtility::Vector(0.0, -6.5));

	//std::vector<GLCircle> circles = { glcircle, glcircle2};
	std::vector<GLCircle> circles = build_circles(100, 70);

	// setting borders and their normals 
	struct {
		std::pair<double, GUtility::Vector> up = std::make_pair(1.0, GUtility::Vector(0.0, -1.0));
		std::pair<double, GUtility::Vector> right = std::make_pair(1.0, GUtility::Vector(-1.0, 0.0));
		std::pair<double, GUtility::Vector> bottom = std::make_pair(-1.0, GUtility::Vector(0.0, 1.0));
		std::pair<double, GUtility::Vector> left = std::make_pair(-1.0, GUtility::Vector(1.0, 0.0));
	} BORDERS;

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	double deltaTime = 0.0;
	double lastFrame = 0.0;
	double FPS_counter = 0;
	double FPS_accum = 0;

	// render loop
	// -----------
	shaderProgram.use();
	while (!glfwWindowShouldClose(window)) {
		// updating delta time
		double currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;
		if (FPS_counter > 100) {
			std::cout << "Avg. FPS: " << FPS_accum / FPS_counter << std::endl;
			FPS_counter = 0;
			FPS_accum = 0;
		}
		else {
			FPS_counter++;
			FPS_accum += 1.0 / deltaTime;
		}

		// rendering commands here
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);	// state-setting function
		glClear(GL_COLOR_BUFFER_BIT);			// state-using function

		for (auto &glcircle : circles) {
			// checking for borders
			auto position = glcircle.circle.get_position();
			//std::cout << position.first << " " << position.second << std::endl;
			double radius = glcircle.circle.get_radius();
			if (position.first + radius * 1.0/ratio >= BORDERS.right.first) {
				glcircle.circle.collision(BORDERS.right.second);
				glcircle.circle.set_position(BORDERS.right.first - radius * 1.0/ratio, position.second);
			}
			else if (position.first - radius * 1.0/ratio <= BORDERS.left.first) {
				glcircle.circle.collision(BORDERS.left.second);
				glcircle.circle.set_position(BORDERS.left.first + radius * 1.0/ratio, position.second);
			}
			else if (position.second + radius >= BORDERS.up.first) {
				glcircle.circle.collision(BORDERS.up.second);
				glcircle.circle.set_position(position.first, BORDERS.up.first - radius);
			}
			else if (position.second - radius <= BORDERS.bottom.first) {
				glcircle.circle.collision(BORDERS.bottom.second);
				glcircle.circle.set_position(position.first, BORDERS.bottom.first + radius);
			}

			// updating circle's position
			glcircle.circle.step(deltaTime);
			glcircle.bind();

			// making everything proportional and changing position of objects
			glm::mat4 trans1 = glm::mat4(1.0);
			trans1 = glm::translate(trans1, glm::vec3(position.first, position.second, 0.0));
			if (ratio > 1) {
				trans1 = glm::scale(trans1, glm::vec3(1.0f/ratio, 1.0f, 1.0f));
			}
			else {
				trans1 = glm::scale(trans1, glm::vec3(1.0f, ratio, 1.0f));
			} 
			unsigned int transformLoc = glGetUniformLocation(shaderProgram.ID, "transform");
			glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));

			glcircle.draw();
		}

		glfwSwapBuffers(window);
		glfwPollEvents();

		/*
		// checking for borders
		auto position = glcircle.circle.get_position();
		//std::cout << position.first << " " << position.second << std::endl;
		double radius = glcircle.circle.get_radius();
		if (position.first + radius * 1.0/ratio >= BORDERS.right.first) {
			glcircle.circle.collision(BORDERS.right.second);
			glcircle.circle.set_position(BORDERS.right.first - radius * 1.0/ratio, position.second);
			glcircle.circle.deltas["right_impulse"] = -glcircle.circle.deltas["right_impulse"];
		}
		else if (position.first - radius * 1.0/ratio <= BORDERS.left.first) {
			glcircle.circle.collision(BORDERS.left.second);
			glcircle.circle.set_position(BORDERS.left.first + radius * 1.0/ratio, position.second);
			glcircle.circle.deltas["right_impulse"] = -glcircle.circle.deltas["right_impulse"];
		}
		else if (position.second + radius >= BORDERS.up.first) {
			glcircle.circle.collision(BORDERS.up.second);
			glcircle.circle.set_position(position.first, BORDERS.up.first - radius);
			double current = glfwGetTime();
			std::cout << current - last << std::endl;
			last = current;
		}
		else if (position.second - radius <= BORDERS.bottom.first) {
			glcircle.circle.collision(BORDERS.bottom.second);
			glcircle.circle.set_position(position.first, BORDERS.bottom.first + radius);
			double current = glfwGetTime();
			std::cout << current - last << std::endl;
			last = current;
		}

		// updating circle's position
		glcircle.circle.step(deltaTime);
		glcircle.bind();

		// making everything proportional and changing position of objects
		glm::mat4 trans1 = glm::mat4(1.0);
		trans1 = glm::translate(trans1, glm::vec3(position.first, position.second, 0.0));
		if (ratio > 1) {
			trans1 = glm::scale(trans1, glm::vec3(1.0f/ratio, 1.0f, 1.0f));
		}
		else {
			trans1 = glm::scale(trans1, glm::vec3(1.0f, ratio, 1.0f));
		}
		unsigned int transformLoc = glGetUniformLocation(shaderProgram.ID, "transform");
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans1));

		glcircle.draw();

		// check and call events and swap the buffers
		glfwSwapBuffers(window);
		glfwPollEvents();
		*/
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
std::vector<GLCircle> build_circles(int number, int polygons) {
	std::random_device rd;
	std::mt19937 generator(rd());
	std::uniform_real_distribution<double> posRand(-0.9, 0.9);
	std::uniform_real_distribution<double> radRand(0.05, 0.1);
	std::uniform_real_distribution<double> gravRand(-0.3, -0.1);
	std::uniform_real_distribution<double> impRand(-0.3, 0.3);

	std::vector<GLCircle> result;
	for (int i = 0; i < number; i++) {
		Circle tmpCircle = Circle(posRand(generator), posRand(generator), radRand(generator), 0.8);
		tmpCircle.add_force_vector("gravity", GUtility::Vector(0.0, gravRand(generator)));
		//tmpCircle.add_force_vector("horiz_impulse", GUtility::Vector(impRand(generator), 0.0));
		tmpCircle.add_delta("gravity", GUtility::Vector(0.0, -0.2));
		result.push_back(
			GLCircle(
				tmpCircle,
				0,
				polygons
			)
		);
	}
	return result;
}