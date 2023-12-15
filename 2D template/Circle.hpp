#pragma once

#include "utility.hpp"
#include <utility>
#include <vector>
#include <map>
#include <string>

// ___________________ Circle class _________________________
class Circle {
	friend class GLCircle;
	friend void circle_collision(Circle &c1, Circle &c2);
public:
	Circle();
	Circle(double _x, double _y, double _radius = 1.0, double _elast_coefficient = 1.0);

	// functions for managing force vectors
	bool add_force_vector(std::string name, GUtility::Vector vec);
	bool delete_force_vector(std::string name);
	bool change_force_vector(std::string name, GUtility::Vector vec);
	GUtility::Result<GUtility::Vector> get_force_vector(std::string name);
	void delete_force_vectors();
	void copy_forces_and_deltas(Circle& circle);

	// functions for managing force vectors' deltas
	bool add_delta(std::string name, GUtility::Vector delta);
	bool delete_delta(std::string name);
	bool change_delta(std::string name, GUtility::Vector vec);
	GUtility::Result<GUtility::Vector> get_delta(std::string name);

	void set_position(double _x, double _y);
	GUtility::Vector get_position();
	GUtility::Vector get_velocity();
	double get_radius();
	void set_mass(double _mass);
	void collision(GUtility::Vector normal);

	void step(double delta);

private:
	double x;
	double y;
	double radius;
	std::map<std::string, GUtility::Vector> force_vectors;
	std::map<std::string, GUtility::Vector> deltas;
	GUtility::Vector velocity;
	double elast_coefficient;
	double mass;

	void calculate_velocity();
};


// ____________________________ GLCircle class _________________________________
class GLCircle {
public:
	Circle circle;

	GLCircle() = delete;
	GLCircle(Circle _circle, unsigned int _shader_offset, unsigned int _triangles = 30);

	void set_color(unsigned int shader_ID, std::string uniform_name, GUtility::Vector _color);

	void bind();
	void draw();

private:	
	unsigned int VBO;
	unsigned int VAO;
	unsigned int shader_offset;
	unsigned int poly_number;
	std::vector<double> polygons;

	GUtility::Vector color;
	unsigned int color_uniform_location;
	bool write_in_color_uniform;

	std::vector<double> build_polygons(Circle circle);
};
