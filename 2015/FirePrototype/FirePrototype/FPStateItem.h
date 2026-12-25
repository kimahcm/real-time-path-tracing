#ifndef FPSTATEITEM_H
#define FPSTATEITEM_H

#include "math3d.h"

#include <OVR_CAPI.h>
#include <ctime>

namespace fpn {

	// ------------------------------------------------------------- State Item class:

	// This class handles the state item which is sent everytime the Rift is moved 
	// to the Rendering thread, with all the information which is needed to perform
	// new rendered images with Maxwell Fire

	class FPStateItem
	{
	private:
		Vector3D m_position_right;
		Quaternion m_orientation_right;

		Vector3D m_position_left;
		Quaternion m_orientation_left;

		clock_t timer;

	public:
		FPStateItem(Vector3D positionRight, Quaternion orientationRight, Vector3D positionLeft, Quaternion orientationLeft);
		~FPStateItem();

		void setPositionRight(const Vector3D positionRight);
		void setOrientationRight(const Quaternion orientationRight);
		void setPositionLeft(const Vector3D positionLeft);
		void setOrientationLeft(const Quaternion orientationLeft);

		const Vector3D getPositionRight();
		const Quaternion getOrientationRight();
		const Vector3D getPositionLeft();
		const Quaternion getOrientationLeft();

		const clock_t getTimer();
	};
}


#endif

