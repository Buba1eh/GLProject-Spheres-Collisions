#include "Circle.hpp"
#include <iostream>
using namespace std;

int main() {
	Circle circle(0.0, 0.0, 2.5, 1.0);

	circle.add_force_vector("right_impulse", GUtility::Vector(2.0, 0.0));
	circle.add_force_vector("gravity", GUtility::Vector(0.0, -9.8));
	circle.collision(GUtility::Vector(-1.0, 1.0));

	auto result = circle.get_velocity();
	cout << result << endl;
}