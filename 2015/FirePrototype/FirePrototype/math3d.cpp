#include "stdafx.h"
#include "math3d.h"

using namespace std;

namespace fpn {

	// ----------------------------------------------------------------- Definition of Methods to handle Geometric operations:

	// ----------------------------------------------- Vector operations:
	Vector3D Add(Vector3D a, Vector3D b)
	{
		Vector3D ret;
		ret.x = a.x + b.x;
		ret.y = a.y + b.y;
		ret.z = a.z + b.z;
		return ret;
	}

	Vector3D Substract(Vector3D a, Vector3D b)
	{
		Vector3D ret;
		ret.x = a.x - b.x;
		ret.y = a.y - b.y;
		ret.z = a.z - b.z;
		return ret;
	}

	Vector3D Multiply(Vector3D a, Vector3D b)
	{
		Vector3D ret;
		ret.x = a.x*b.x;
		ret.y = a.y*b.y;
		ret.z = a.z*b.z;
		return ret;
	}

	Vector3D MultiplyWithScalar(float scalar, Vector3D a)
	{
		Vector3D ret;
		ret.x = a.x*scalar;
		ret.y = a.y*scalar;
		ret.z = a.z*scalar;
		return ret;
	}

	double Magnitude(Vector3D a)
	{
		double ret;
		ret = sqrt(a.x*a.x + a.y*a.y + a.z*a.z);
		return ret;
	}

	Vector3D Normalize(Vector3D a)
	{
		Vector3D ret;
		ret.x = a.x / Magnitude(a);
		ret.y = a.y / Magnitude(a);
		ret.z = a.z / Magnitude(a);
		return ret;
	}

	Vector3D CrossProduct(Vector3D a, Vector3D b)
	{
		Vector3D ret;
		ret.x = a.y * b.z - b.y * a.z;
		ret.y = a.z * b.x - b.z * a.x;
		ret.z = a.x * b.y - b.x * a.y;
		return ret;
	}

	double DotProduct(Vector3D a, Vector3D b)
	{
		double ret;
		ret = a.x * b.x + a.y * b.y + a.z * b.z;
		return ret;
	}

	// ----------------------------------------------- Matrix operations:
	Matrix3 Transpose(Matrix3 m)
	{
		Matrix3 ret;

		ret.column0.x = m.column0.x;
		ret.column0.y = m.column1.x;
		ret.column0.z = m.column2.x;

		ret.column1.x = m.column0.y;
		ret.column1.y = m.column1.y;
		ret.column1.z = m.column2.y;

		ret.column2.x = m.column0.z;
		ret.column2.y = m.column1.z;
		ret.column2.z = m.column2.z;

		return ret;
	}

	Matrix4 Transpose4(Matrix4 m)
	{
		Matrix4 ret;

		ret.m[0] = m.m[0];
		ret.m[1] = m.m[4];
		ret.m[2] = m.m[8];
		ret.m[3] = m.m[12];

		ret.m[4] = m.m[1];
		ret.m[5] = m.m[5];
		ret.m[6] = m.m[9];
		ret.m[7] = m.m[13];

		ret.m[8] = m.m[2];
		ret.m[9] = m.m[6];
		ret.m[10] = m.m[10];
		ret.m[11] = m.m[14];

		ret.m[12] = m.m[3];
		ret.m[13] = m.m[7];
		ret.m[14] = m.m[11];
		ret.m[15] = m.m[15];

		return ret;
	}

	Vector3D Transform(Matrix3 m, Vector3D a)
	{
		// Result should be: ret = M*a

		Matrix3 trans = Transpose(m);

		Vector3D ret;

		ret.x = trans.column0.x*a.x + trans.column0.y*a.y + trans.column0.z* a.z;
		ret.y = trans.column1.x*a.x + trans.column1.y*a.y + trans.column1.z* a.z;
		ret.z = trans.column2.x*a.x + trans.column2.y*a.y + trans.column2.z* a.z;

		return ret;
	}

	Matrix4 InverseOrthogonalMatrix(Matrix3 A, Vector3D t)
	{
		// Matrix "A" can be inverted only if its determinant is not 0
		// Thus: A-1 = ATb - ATt (iif A is orthogonal)

		Matrix4 ret;

		Matrix3 trans_A = Transpose(A);
		Vector3D vect_t = Transform(A, t);

		ret.m[0] = trans_A.column0.x;
		ret.m[1] = trans_A.column0.y;
		ret.m[2] = trans_A.column0.z;
		ret.m[3] = 0.0f;

		ret.m[4] = trans_A.column1.x;
		ret.m[5] = trans_A.column1.y;
		ret.m[6] = trans_A.column1.z;
		ret.m[7] = 0.0f;

		ret.m[8] = trans_A.column2.x;
		ret.m[9] = trans_A.column2.y;
		ret.m[10] = trans_A.column2.z;
		ret.m[11] = 0.0f;

		ret.m[12] = -vect_t.x;
		ret.m[13] = -vect_t.y;
		ret.m[14] = -vect_t.z;
		ret.m[15] = 1.0f;

		return ret;

	}

	// ---------------------------------------------------------------------- Quaternion operations:
	Quaternion QuaternionFromAngleAxis(float angle, Vector3D axis)
	{
		Quaternion quat;
		Vector3D axisi;

		// axisi = Normalize(axis);

		axisi = axis;

		float s = sinf((DTOR*angle) / 2);

		quat.ijk.x = axisi.x * s;
		quat.ijk.y = axisi.y * s;
		quat.ijk.z = axisi.z * s;
		quat.s = cosf((DTOR*angle) / 2);

		return quat;
	}

	Quaternion QuaternionFromToVectors(Vector3D from, Vector3D to)
	{
		Quaternion quat;

		float normaFrom_x_normaTo = (float)(sqrt(DotProduct(from, from) * DotProduct(to, to)));
		float real_part = normaFrom_x_normaTo + DotProduct(from, to);

		Vector3D w;

		if (real_part < 1.e-6f * normaFrom_x_normaTo)
		{
			// If "u" and "v" belong to the same direction but oppose each other
			// we must rotate 180 degrees with respect to an arbitrary axis.

			real_part = 0.0f;

			if (abs(from.x) > abs(from.z))
			{
				w.x = -from.y;
				w.y = from.x;
				w.z = 0.0f;

				w = Normalize(w);
			}
			else
			{
				w.x = 0.0f;
				w.y = -from.z;
				w.z = from.y;

				w = Normalize(w);
			}
		}
		else
		{
			w = CrossProduct(from, to);
		}

		quat.ijk.x = w.x;
		quat.ijk.y = w.y;
		quat.ijk.z = w.z;

		quat.s = real_part;

		return quat;

	}

	Quaternion Multiply(Quaternion a, Quaternion b)
	{
		// By multiplying "a" and "b" we apply the rotation of quaternion "b" to queaternion "a"

		Quaternion quat;

		quat.ijk.x = a.s * b.ijk.x + a.ijk.x * b.s + a.ijk.y * b.ijk.z - a.ijk.z * b.ijk.y;
		quat.ijk.y = a.s * b.ijk.y + a.ijk.y * b.s + a.ijk.z * b.ijk.x - a.ijk.x * b.ijk.z;
		quat.ijk.z = a.s * b.ijk.z + a.ijk.z * b.s + a.ijk.x * b.ijk.y - a.ijk.y * b.ijk.x;
		quat.s = a.s * b.s - a.ijk.x * b.ijk.x - a.ijk.y * b.ijk.y - a.ijk.z * b.ijk.z;

		return quat;

	}

	Quaternion Conjugate(Quaternion a)
	{
		// The conjugate of a quaternion is its inverse

		Quaternion quat;

		quat.ijk.x = -a.ijk.x;
		quat.ijk.y = -a.ijk.y;
		quat.ijk.z = -a.ijk.z;

		quat.s = a.s;

		return quat;
	}

	Vector3D RotateWithQuaternion(Vector3D a, Quaternion q)
	{
		// By multiplying a quaternion "q" with a vector "v" we apply the quaternion's rotation to the vector

		Vector3D vec;
		Vector3D vec_norm = a;

		Quaternion q_vector;
		q_vector.ijk.x = vec_norm.x;
		q_vector.ijk.y = vec_norm.y;
		q_vector.ijk.z = vec_norm.z;
		q_vector.s = 0.0f;

		Quaternion q_res;

		q_res = Multiply(Multiply(q, q_vector), Conjugate(q));

		vec.x = q_res.ijk.x;
		vec.y = q_res.ijk.y;
		vec.z = q_res.ijk.z;

		return Normalize(vec);
	}

	Matrix4 QuaternionToMatrix4(Quaternion q)
	{
		Matrix4 ret;

		//Col 1
		ret.m[0] = 1.0f - 2.0f*pow(q.ijk.y, 2) - 2.0f*pow(q.ijk.z, 2);
		ret.m[4] = 2.0f*q.ijk.x*q.ijk.y - 2.0f*q.ijk.z*q.s;
		ret.m[8] = 2.0f*q.ijk.x*q.ijk.z + 2.0f*q.ijk.y*q.s;
		ret.m[12] = 0.0f;

		//Col 2
		ret.m[1] = 2.0f*q.ijk.x*q.ijk.y + 2.0f*q.ijk.z*q.s;
		ret.m[5] = 1.0f - 2.0f*pow(q.ijk.x, 2) - 2.0f*pow(q.ijk.z, 2);
		ret.m[9] = 2.0f*q.ijk.y*q.ijk.z - 2.0f*q.ijk.x*q.s;
		ret.m[13] = 0.0f;

		//Col 3
		ret.m[2] = 2.0f*q.ijk.x*q.ijk.z - 2.0f*q.ijk.y*q.s;
		ret.m[6] = 2.0f*q.ijk.y*q.ijk.z + 2.0f*q.ijk.x*q.s;
		ret.m[10] = 1.0f - 2.0f*pow(q.ijk.x, 2) - 2.0f*pow(q.ijk.y, 2);
		ret.m[14] = 0.0f;

		ret.m[3] = 0.0f;
		ret.m[7] = 0.0f;
		ret.m[11] = 0.0f;
		ret.m[15] = 1.0f;

		return ret;
	}

	// ------------------------------------------------------------------------ Precision operations:
	float Pround(float x, int precision)
	{
		if (x == 0.)
		{
			return x;
		}

		int ex = floor(log10(abs(x))) - precision + 1;
		float div = pow(10.0f, ex);
		return floor(x / div + 0.5f) * div;
	}
}