#include "utility.hpp"
#include <iostream>
using namespace std;

int main() {
	GUtility::Vector vect(10, 5);
	cout << vect << endl;
	cout << vect.length() << endl;
	cout << vect.normalize()*GUtility::Vector(5, 8.3) << endl;
}