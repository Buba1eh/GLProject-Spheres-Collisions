#pragma once

namespace GUtility {
	const double PI = 3.1415926535;

	class Vector {
	public:
		Vector(double _x = 0, double _y = 0, double _z = 0);
		Vector(const Vector& vec);
		
		double length() const;
		Vector normalize();
		double& get_x() { return x; }
		double& get_y() { return y; }
		double& get_z() { return z; }
		void set_x(double _x) { x = _x; }
		void set_y(double _y) { y = _y; }
		void set_z(double _z) { z = _z; }
		void set(double _x, double _y, double _z) { x = _x; y = _y; z = _z; }
		void set(const Vector& vec) { x = vec.x; y = vec.y; z = vec.z; }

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