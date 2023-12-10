#include <iostream>

#include "utility.hpp"

GUtility::Vector::Vector(double _x, double _y, double _z) : x(_x), y(_y), z(_z) {};
GUtility::Vector::Vector(const Vector& vec) : x(vec.x), y(vec.y), z(vec.z) {};

double GUtility::Vector::length() const {
	return sqrt(pow(x, 2) + pow(y, 2) + pow(z, 2));
}
GUtility::Vector GUtility::Vector::normalize() {
	double len = length();
	return Vector(x / len, y / len, z / len);
}
GUtility::Vector GUtility::Vector::operator+(const GUtility::Vector& vec) {
	return Vector(x + vec.x, y + vec.y, z + vec.z);
}
GUtility::Vector GUtility::Vector::operator+(const double val) {
	return Vector(x + val, y + val, z + val);
}
GUtility::Vector GUtility::Vector::operator-(const GUtility::Vector& vec) {
	return Vector(x - vec.x, y - vec.y, z - vec.z);
}
GUtility::Vector GUtility::Vector::operator-(const double val) {
	return Vector(x - val, y - val, z - val);
}
GUtility::Vector GUtility::Vector::operator-() {
	return Vector(-x, -y, -z);
}
std::ostream& operator<<(std::ostream& os, GUtility::Vector vec) {
	return os << vec.get_x() << " " << vec.get_y() << " " << vec.get_z();
}
GUtility::Vector GUtility::Vector::operator*(const GUtility::Vector& vec) {
	return Vector(x * vec.x, y * vec.y, z * vec.z);
}
GUtility::Vector GUtility::Vector::operator*(const double val) {
	return Vector(x * val, y * val, z * val);
}
double GUtility::dot(Vector vec1, Vector vec2) {
	return 
		vec1.get_x() * vec2.get_x() + 
		vec1.get_y() * vec2.get_y() +
		vec1.get_z() * vec2.get_z();
}
GUtility::Result<double> GUtility::angle(GUtility::Vector vec1, GUtility::Vector vec2) {
	double length_composition = vec1.length() * vec2.length();
	if (length_composition == 0)
		return GUtility::Result<double>(false, 0.0);
	
	return GUtility::Result<double>(
		true, 
		acos(GUtility::dot(vec1, vec2) / length_composition)
	);
}
