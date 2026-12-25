#ifndef MATH3D_H
#define MATH3D_H

#include <math.h>

using namespace std;

namespace fpn {

	#define ABS(x)		(x < 0 ? -(x) : (x))
	#define MIN(x,y)	(x < y ? x : y)
	#define MAX(x,y)	(x > y ? x : y)
	#define TRUE		1
	#define FALSE		0
	#define ESC			27
	#define PI			3.141592653589793238462643
	#define DTOR		0.0174532925					// degrees to radians
	#define RTOD		57.2957795						// radians to degrees

	// ---------------------------------------------------------------- Geometry defitions:

	typedef struct {

		double x, y, z;

	} Vector3D;

	typedef struct {

		double r, g, b;

	} Colour;

	typedef struct {

		Vector3D column0;
		Vector3D column1;
		Vector3D column2;

	} Matrix3;


	typedef struct {

		float m[16];

	} Matrix4;

	typedef struct {

		Vector3D ijk;
		float s;

	} Quaternion;

	// ----------------------------------------------------------------- Declaration of Methods to handle Geometric operations:

	// ----------------------------------------------- Vector operations:
	Vector3D Add(Vector3D a, Vector3D b);
	Vector3D Substract(Vector3D a, Vector3D b);
	Vector3D Multiply(Vector3D a, Vector3D b);
	Vector3D MultiplyWithScalar(float scalar, Vector3D a);
	double Magnitude(Vector3D a);
	Vector3D Normalize(Vector3D a);
	Vector3D CrossProduct(Vector3D a, Vector3D b);
	double DotProduct(Vector3D a, Vector3D b);

	// ----------------------------------------------- Matrix operations:
	Matrix3 Transpose(Matrix3 m);
	Matrix4 Transpose4(Matrix4 m);
	Vector3D Transform(Matrix3 m, Vector3D a);
	Matrix4 InverseOrthogonalMatrix(Matrix3 A, Vector3D t);
	
	// ---------------------------------------------------------------------- Quaternion operations:
	Quaternion QuaternionFromAngleAxis(float angle, Vector3D axis);
	Quaternion QuaternionFromToVectors(Vector3D from, Vector3D to);
	Quaternion Multiply(Quaternion a, Quaternion b);
	Quaternion Conjugate(Quaternion a);
	Vector3D RotateWithQuaternion(Vector3D a, Quaternion q);
	Matrix4 QuaternionToMatrix4(Quaternion q);

	// ---------------------------------------------------------- Precision operations:
	float Pround(float x, int precision);
}

#endif

