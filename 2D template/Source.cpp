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

std::vector<GLCircle> build_circles(int number, int polygons, unsigned int shader_ID);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);

int width = 1000;
int height = 1000;
double ratio = (double)width / height;

bool LEFT_BUTTON_PRESSED = false;
double mouse_x_pos = 0.0;
double mouse_y_pos = 0.0;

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
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// build and compile our shader program
	// ------------------------------------
	Shader shaderProgram("shader.vert", "shader.frag");

	// set up vertex data (and buffers) and configure vertex attributes
	// ---------------------------------------------------------------
	std::vector<GLCircle> circles = build_circles(15, 70, shaderProgram.ID);
	
	/*
	std::vector<GLCircle> circles = {
		GLCircle(Circle(-0.2, 0.0, 0.1), 0, 70),
		GLCircle(Circle(0.5, 0.0, 0.1), 0, 70),
		//GLCircle(Circle(0.0, 0.5, 0.3, 0.8), 0, 70),
		//GLCircle(Circle(0.0, -0.5, 0.4, 0.8), 0, 70)
	};
	circles[0].circle.add_force_vector("impulse", GUtility::Vector(0.5, 0.0));
	circles[1].circle.add_force_vector("impulse", GUtility::Vector(-0.5, 0.0));
	circles[1].circle.add_force_vector("impulse2", GUtility::Vector(-0.5, 0.1));
	//circles[2].circle.add_force_vector("impulse", GUtility::Vector(-0.1, 0.3));
	//circles[3].circle.add_force_vector("impulse", GUtility::Vector(0.4, -0.1));
	circles[0].set_color(shaderProgram.ID, "ourColor", GUtility::Vector(1.0, 0.0, 0.0));
	circles[1].set_color(shaderProgram.ID, "ourColor", GUtility::Vector(0.0, 1.0, 0.0));
	//circles[2].set_color(shaderProgram.ID, "ourColor", GUtility::Vector(0.0, 0.0, 1.0));
	//circles[3].set_color(shaderProgram.ID, "ourColor", GUtility::Vector(1.0, 1.0, 0.0));
	*/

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
	Circle* grabbed = nullptr;
	Circle copy;
	shaderProgram.use();
	while (!glfwWindowShouldClose(window)) {
		// updating delta time
		double currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;
		if (deltaTime >= 0.05)
			deltaTime = 0.05;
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

		for (auto glc1 = circles.begin(); glc1 != circles.end(); ++glc1){
			for (auto glc2 = next(glc1); glc2 != circles.end(); ++glc2) {
				double radSum = glc1->circle.get_radius() +
					glc2->circle.get_radius();
				auto glc1Center = glc1->circle.get_position();
				auto glc2Center = glc2->circle.get_position();
				double distance = sqrt(
					pow(glc1Center.x * ratio - glc2Center.x * ratio, 2) +
					pow(glc1Center.y - glc2Center.y, 2)
				);
				
				if (distance < radSum) {
					double overlap = 0.5 * (distance - glc1->circle.get_radius() - glc2->circle.get_radius());
					
					glc1->circle.set_position(
						glc1Center.x - overlap * (glc1Center.x - glc2Center.x) / distance,
						glc1Center.y - overlap * (glc1Center.y - glc2Center.y) / distance
					);
					glc2->circle.set_position(
						glc2Center.x + overlap * (glc1Center.x - glc2Center.x) / distance,
						glc2Center.y + overlap * (glc1Center.y - glc2Center.y) / distance
					);

					circle_collision(glc1->circle, glc2->circle);
				}
			}
		}

		for (auto &glcircle : circles) {
			// checking for borders
			auto position = glcircle.circle.get_position();
			//std::cout << position.first << " " << position.second << std::endl;
			double radius = glcircle.circle.get_radius();
			if (position.x + radius * 1.0/ratio >= BORDERS.right.first) {
				glcircle.circle.collision(BORDERS.right.second);
				glcircle.circle.set_position(BORDERS.right.first - radius * 1.0/ratio, glcircle.circle.get_position().y);
			}
			if (position.x - radius * 1.0/ratio <= BORDERS.left.first) {
				glcircle.circle.collision(BORDERS.left.second);
				glcircle.circle.set_position(BORDERS.left.first + radius * 1.0/ratio, glcircle.circle.get_position().y);
			}
			if (position.y + radius >= BORDERS.up.first) {
				glcircle.circle.collision(BORDERS.up.second);
				glcircle.circle.set_position(glcircle.circle.get_position().x, BORDERS.up.first - radius);
			}
			if (position.y - radius <= BORDERS.bottom.first) {
				glcircle.circle.collision(BORDERS.bottom.second);
				glcircle.circle.set_position(glcircle.circle.get_position().x, BORDERS.bottom.first + radius);
			}

			// print mouse status and position
			std::cout << "Is left button presed: " << (LEFT_BUTTON_PRESSED ? "TRUE" : "FALSE") << std::endl;
			std::cout << "\tX: " << mouse_x_pos << std::endl;
			std::cout << "\tY: " << mouse_y_pos << std::endl;

			// checking if mouse is in one of the circles
			if (LEFT_BUTTON_PRESSED && !grabbed) {
				for (auto &glcircle : circles) {
					double distance = sqrt(
						pow(glcircle.circle.get_position().x - mouse_x_pos, 2) +
						pow(glcircle.circle.get_position().y - mouse_y_pos, 2)
					);
					if (distance <= glcircle.circle.get_radius()) {
						glcircle.circle.delete_force_vector("mouse");
						copy = glcircle.circle;
						glcircle.circle.delete_force_vectors();
						grabbed = &glcircle.circle;
						break;
					}
				}
			} else if(!LEFT_BUTTON_PRESSED && grabbed) {
				grabbed->copy_forces_and_deltas(copy);
				grabbed = nullptr;
			}

			if (grabbed) {
				std::cout << "GRABBED" << std::endl;
				if (grabbed->get_force_vector("mouse").status) {
					grabbed->change_force_vector("mouse", GUtility::Vector(
						(mouse_x_pos - grabbed->get_position().x) * 10.0,
						(mouse_y_pos - grabbed->get_position().y) * 10.0
					));
				}
				else {
					grabbed->add_force_vector("mouse", GUtility::Vector(
						(mouse_x_pos - grabbed->get_position().x) * 10.0,
						(mouse_y_pos - grabbed->get_position().y) * 10.0
					));
				}
			}

			// updating circle's position
			glcircle.circle.step(deltaTime);
			glcircle.bind();

			// making everything proportional and changing position of objects
			glm::mat4 trans1 = glm::mat4(1.0);
			trans1 = glm::translate(trans1, glm::vec3(position.x, position.y, 0.0));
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
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
		LEFT_BUTTON_PRESSED = true;
	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
		LEFT_BUTTON_PRESSED = false;
} 
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos){
	mouse_x_pos = xpos / (width / 2.0) - 1.0;
	mouse_y_pos = -ypos / (height / 2.0) + 1.0;
}

std::vector<GLCircle> build_circles(int number, int polygons, unsigned int shader_ID) {
	std::random_device rd;
	std::mt19937 generator(rd());
	std::uniform_real_distribution<double> posXRand(-0.9, 0.9);
	std::uniform_real_distribution<double> posYRand(-0.9, 0.9);
	std::uniform_real_distribution<double> radRand(0.05, 0.1);
	std::uniform_real_distribution<double> gravRand(-0.3, -0.3);
	std::uniform_real_distribution<double> impRand(-0.3, 0.3);
	std::uniform_real_distribution<double> colorRand(0.0, 1.0);

	std::vector<GLCircle> result;
	for (int i = 0; i < number; i++) {
		Circle tmpCircle = Circle(posXRand(generator), posYRand(generator), 0.1/*radRand(generator)*/, 0.6);
		tmpCircle.add_force_vector("gravity", GUtility::Vector(0.0, gravRand(generator)));
		tmpCircle.add_force_vector("horiz_impulse", GUtility::Vector(impRand(generator), 0.0));
		//tmpCircle.add_delta("horiz_impulse", GUtility::Vector(posXRand(generator), 0.0));
		tmpCircle.add_delta("gravity", GUtility::Vector(0.0, -0.6));
		GLCircle tmpGLCircle = GLCircle(tmpCircle, 0, polygons);
		tmpGLCircle.set_color(shader_ID, "ourColor", GUtility::Vector(colorRand(generator), colorRand(generator), colorRand(generator)));

		result.push_back(tmpGLCircle);
	}

	return result;
}