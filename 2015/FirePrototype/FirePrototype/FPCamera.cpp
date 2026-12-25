#include "stdafx.h"
#include "FPCamera.h"

namespace fpn {

	void UpdateCameraOrientation(CameraEuler& cam, Quaternion quat)
	{
		Vector3D ejeX, ejeY, ejeZ;
		Quaternion quatX, quatY, quatZ, quat_res;

		ejeX.x = 1.0f;
		ejeX.y = 0.0f;
		ejeX.z = 0.0f;

		ejeY.x = 0.0f;
		ejeY.y = 1.0f;
		ejeY.z = 0.0f;

		ejeZ.x = 0.0f;
		ejeZ.y = 0.0f;
		ejeZ.z = 1.0f;

		quatX = QuaternionFromAngleAxis(cam.pitch, ejeX);
		quatY = QuaternionFromAngleAxis(cam.yaw, ejeY);
		quatZ = QuaternionFromAngleAxis(cam.roll, ejeZ);

		quat_res = quatX;

		quat_res = Multiply(quat_res, quatY);
		quat_res = Multiply(quat_res, quatZ);

		cam.orientation = quat_res;
	}

	void UpdateAxisAngles(CameraEuler& cam, Quaternion quat)
	{
		// We have to test for singularities (north & south pole)
		// Previous operations as quat might not be normalized
		double sqw = quat.s*quat.s;
		double sqx = quat.ijk.x*quat.ijk.x;
		double sqy = quat.ijk.y*quat.ijk.y;
		double sqz = quat.ijk.z*quat.ijk.z;

		double unit = sqx + sqy + sqz + sqw;	// If quat is normalized, it is equal to one; otherwise it is a correction factor		
		double sing = quat.ijk.x * quat.ijk.y + quat.ijk.z * quat.s;
		if (sing == 0.499*unit)
		{
			// North pole singularity
			cam.yaw = 2 * atan2(quat.ijk.x, (double)quat.s);
			cam.pitch = PI / 2.0f;
			cam.roll = 0.0f;
		}
		else if (sing == -0.499*unit)
		{
			// South pole singularity
			cam.yaw = 2 * atan2(quat.ijk.x, (double)quat.s);
			cam.pitch = PI / 2.0f;
			cam.roll = 0.0f;
		}
		else
		{
			cam.yaw = atan2(2 * quat.ijk.y * quat.s - 2 * quat.ijk.x * quat.ijk.z, 1 - 2 * (quat.ijk.y * quat.ijk.y) - 2 * (quat.ijk.z * quat.ijk.z));
			cam.pitch = asin(2 * quat.ijk.x * quat.ijk.y + 2 * quat.ijk.z * quat.s);
			cam.roll = atan2(2 * quat.ijk.x * quat.s - 2 * quat.ijk.y * quat.ijk.z, 1 - 2 * (quat.ijk.x * quat.ijk.x) - 2 * (quat.ijk.z * quat.ijk.z));
		}
	}

	Vector3D GetForward(CameraEuler cam)
	{
		Vector3D minusZ;

		minusZ.x = 0.0f;
		minusZ.y = 0.0f;
		minusZ.z = -1.0f;

		minusZ = RotateWithQuaternion(minusZ, cam.orientation);

		return minusZ;
	}

	Vector3D GetUp(CameraEuler cam)
	{
		Vector3D ejeY;

		ejeY.x = 0.0f;
		ejeY.y = 1.0f;
		ejeY.z = 0.0f;

		ejeY = RotateWithQuaternion(ejeY, cam.orientation);

		return ejeY;
	}
}

