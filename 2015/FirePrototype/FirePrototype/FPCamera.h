#ifndef FPCAMERA_H
#define FPCAMERA_H

#include "math3d.h"

namespace fpn {

	// Camera characterization
	typedef struct {

		float yaw;					// Rotation around the Y axis -> Heading
		float pitch;				// Rotation around the X axis -> Attitude
		float roll;					// Rotation around the Z axis -> Bank
		Quaternion orientation;		// Cached Quaternion equivalent of this Euler object.

	} CameraEuler;

	void UpdateCameraOrientation(CameraEuler& cam, Quaternion quat);
	void UpdateAxisAngles(CameraEuler& cam, Quaternion quat);

	Vector3D GetForward(CameraEuler cam);
	Vector3D GetUp(CameraEuler cam);
}

#endif

