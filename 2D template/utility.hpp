#pragma once

#include <iostream>
#include <random>
#include <cmath>
#include <vector>
#include "Circle.hpp"

namespace GUtility {
	const double PI = 3.1415926535;

	class Vector {
	public:
		Vector(double _x = 0, double _y = 0);
		Vector(const Vector& vec);
		
		double length() const;
		Vector normalize();
		double& get_x() { return x; }
		double& get_y() { return y; }
		void set_x(double _x) { x = _x; }
		void set_y(double _y) { y = _y; }
		void set(double _x, double _y) { x = _x; y = _y; }
		void set(const Vector& vect) { x = vect.x; y = vect.y; }

		Vector operator+(const Vector& vec);
		Vector operator+(const double val);
		Vector operator-(const Vector& vec);
		Vector operator-(const double val);
		Vector operator-();
		Vector operator*(const Vector& vec);
		Vector operator*(const double val);

	private:
		double x;
		double y;
	};
	template <typename T, typename Tstatus = bool>
	struct Result {
		Result() = delete;
		Result(Tstatus _status, T _result) : status(_status), result(_result) {}
		
		Tstatus status;
		T result;
	};

	double dot(Vector vec1, Vector vec2);
};

GUtility::Vector::Vector(double _x, double _y) : x(_x), y(_y) {};
GUtility::Vector::Vector(const Vector& vec) : x(vec.x), y(vec.y) {};

double GUtility::Vector::length() const {
	return sqrt(pow(x, 2) + pow(y, 2));
}
GUtility::Vector GUtility::Vector::normalize() {
	double len = length();
	return Vector(x / len, y / len);
}
GUtility::Vector GUtility::Vector::operator+(const GUtility::Vector& vect) {
	return Vector(x + vect.x, y + vect.y);
}
GUtility::Vector GUtility::Vector::operator+(const double val) {
	return Vector(x + val, y + val);
}
GUtility::Vector GUtility::Vector::operator-(const GUtility::Vector& vect) {
	return Vector(x - vect.x, y - vect.y);
}
GUtility::Vector GUtility::Vector::operator-(const double val) {
	return Vector(x - val, y - val);
}
GUtility::Vector GUtility::Vector::operator-() {
	return Vector(-x, -y);
}
std::ostream& operator<<(std::ostream& os, GUtility::Vector vect) {
	return os << vect.get_x() << " " << vect.get_y();
}
GUtility::Vector GUtility::Vector::operator*(const GUtility::Vector& vect) {
	return Vector(x * vect.x, y * vect.y);
}
GUtility::Vector GUtility::Vector::operator*(const double val) {
	return Vector(x * val, y * val);
}
double GUtility::dot(Vector vec1, Vector vec2) {
	return vec1.get_x() * vec2.get_x() + vec1.get_y() * vec2.get_y();
}