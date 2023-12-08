#pragma once

#include "utility.hpp"
#include <glad/glad.h>
#include <utility>
#include <vector>
#include <map>

#define _USE_MATH_DEFINES
#include<cmath>

class Circle {
	friend class GLCircle;
public:
	Circle();
	Circle(double _x, double _y, double _radius = 1.0, double _elast_coefficient = 1.0);

	bool add_force_vector(std::string name, GUtility::Vector vec);
	bool delete_force_vector(std::string name);
	bool change_force_vector(std::string name, GUtility::Vector vec);
	GUtility::Result<GUtility::Vector> get_force_vector(std::string name);

	bool add_delta(std::string name, GUtility::Vector delta);

	void set_position(double _x, double _y);
	std::pair<double, double> get_position();
	GUtility::Vector get_velocity();
	double get_radius();
	void collision(GUtility::Vector normal);

	void step(double delta);

	std::map<std::string, GUtility::Vector> deltas;
private:
	double x;
	double y;
	double radius;
	std::map<std::string, GUtility::Vector> force_vectors;
	GUtility::Vector velocity;
	double elast_coefficient;
	double mass;

	void calculate_velocity();
};
class GLCircle {
public:
	Circle circle;

	GLCircle() = delete;
	GLCircle(Circle _circle, unsigned int _shader_offset, unsigned int _triangles = 30);

	void bind();
	void draw();

private:	
	unsigned int VBO;
	unsigned int VAO;
	unsigned int shader_offset;
	unsigned int poly_number;
	std::vector<double> polygons;

	std::vector<double> build_polygons(Circle circle);
};

Circle::Circle() :
	x(0.0),
	y(0.0),
	radius(1.0),
	elast_coefficient(1.0),
	mass(1.0) {}
Circle::Circle(double _x, double _y, double _radius, double _elast_coefficient) :
	x(_x),
	y(_y),
	radius(_radius),
	elast_coefficient(_elast_coefficient),
	mass(1.0) {}
bool Circle::add_force_vector(std::string name, GUtility::Vector vec) {
	if (force_vectors.find(name) == force_vectors.end()) {
		force_vectors[name] = vec;
		calculate_velocity();
		return true;
	}

	return false;
}
bool Circle::delete_force_vector(std::string name) {
	auto position = force_vectors.find(name);
	if (position != force_vectors.end()) {
		force_vectors.erase(position);
		calculate_velocity();
		return true;
	}

	return false;
}
bool Circle::change_force_vector(std::string name, GUtility::Vector vec) {
	if (force_vectors.find(name) != force_vectors.end()) {
		force_vectors[name] = vec;
		calculate_velocity();
		return true;
	}

	return false;
}
GUtility::Result<GUtility::Vector> Circle::get_force_vector(std::string name) {
	if (force_vectors.find(name) != force_vectors.end()) {
		return GUtility::Result<GUtility::Vector>(true, force_vectors[name]);
	}

	return GUtility::Result<GUtility::Vector>(false, {});
}
bool Circle::add_delta(std::string name, GUtility::Vector delta) {
	if (deltas.find(name) == deltas.end()) {
		deltas[name] = delta;
		return true;
	}

	return false;
}
void Circle::set_position(double _x, double _y) {
	x = _x;
	y = _y;
}
std::pair<double, double> Circle::get_position() {
	return std::make_pair(x, y);
}
GUtility::Vector Circle::get_velocity() {
	return velocity;
}
double Circle::get_radius() {
	return radius;
}
void Circle::collision(GUtility::Vector normal) {
	if (force_vectors.size() == 0) return;

	std::vector<std::string> forces_to_delete;
	normal = normal.normalize();

	for (auto elem : force_vectors) {
		GUtility::Vector force = elem.second;
		double dot = GUtility::dot(force, normal);
		double mul_dot = dot * 2;
		GUtility::Vector norm_mul_dot = normal * mul_dot;
		GUtility::Vector new_force = force - norm_mul_dot;
		force_vectors[elem.first] = new_force * elast_coefficient;
		
		if (force_vectors[elem.first].length() < 0.0001) {
			forces_to_delete.push_back(elem.first);
		}
	}

	for (auto elem_name : forces_to_delete) {
		delete_force_vector(elem_name);
	}

	calculate_velocity();
}
void Circle::step(double deltaTime) {
	bool changed = false;
	for (auto elem : force_vectors) {
		if (deltas.find(elem.first) != deltas.end()) {
			force_vectors[elem.first] = force_vectors[elem.first] + (deltas[elem.first] * deltaTime);
			changed = true;
		}
	}

	if(changed)
		calculate_velocity();

	x += velocity.get_x() * deltaTime;
	y += velocity.get_y() * deltaTime;

}
void Circle::calculate_velocity() {
	GUtility::Vector new_velocity(0, 0);
	for (auto elem : force_vectors) {
		new_velocity = new_velocity + elem.second;
	}
	velocity = new_velocity;
}

GLCircle::GLCircle(Circle _circle, unsigned int _shader_offset, unsigned int _triangles) : 
	circle(_circle),
	shader_offset(_shader_offset),
	poly_number(_triangles < 2 ? 10 : _triangles)
{
	polygons = build_polygons(circle);
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, polygons.size() * sizeof(double), &polygons.front(), GL_STATIC_DRAW);

	glVertexAttribPointer(shader_offset, 3, GL_DOUBLE, GL_FALSE, 3*sizeof(double), (void*)0);
	glEnableVertexAttribArray(shader_offset);
}
void GLCircle::bind() {
	glBindVertexArray(VAO);
}
void GLCircle::draw() {
	glDrawArrays(GL_TRIANGLES, 0, polygons.size()/3);
}
std::vector<double> GLCircle::build_polygons(Circle circle) {
	if (circle.radius <= 0) circle.radius = 1.0;

	std::vector<double> result;
	double radStep = 2 * GUtility::PI / poly_number;
	double radCurrent = 0.0f;

	for (int i = 0; i < poly_number; i++) {
		// Inserting first triangle point (simillar to all triangles)
		result.insert(result.end(), {0.0, 0.0, 0.0});
		// Inserting second triangle point using current angle
		result.insert(
			result.end(), 
			{ 
				sin(radCurrent) * circle.radius, 
				cos(radCurrent) * circle.radius, 
				0.0f 
			}
		);
		radCurrent += radStep;
		// Inserting third triangle point using incremented angle
		result.insert(
			result.end(), 
			{ 
				sin(radCurrent) * circle.radius, 
				cos(radCurrent) * circle.radius,
				0.0f 
			}
		);
	}
	return result;
}
