#pragma once

namespace GUtility {
	const double PI = 3.1415926535;

	class Vector {
	public:
		Vector(double _x = 0, double _y = 0, double _z = 0);
		Vector(const Vector& vec);
		
		double length() const;
		Vector normalize();

		Vector operator+(const Vector& vec);
		Vector operator+(const double val);
		Vector operator-(const Vector& vec);
		Vector operator-(const double val);
		Vector operator-();
		Vector operator*(const Vector& vec);
		Vector operator*(const double val);

		double x;
		double y;
		double z;
	};
	template <typename T, typename Tstatus = bool>
	struct Result {
		Result() = delete;
		Result(Tstatus _status, T _result) : status(_status), result(_result) {}
		
		Tstatus status;
		T result;
	};

	double dot(Vector vec1, Vector vec2);
	Result<double> angle(Vector vec, Vector vec2);
};