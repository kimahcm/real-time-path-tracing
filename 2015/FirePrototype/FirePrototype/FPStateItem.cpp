#include "stdafx.h"
#include "FPStateItem.h"

namespace fpn {

	FPStateItem::FPStateItem(Vector3D positionRight, Quaternion orientationRight, Vector3D positionLeft, Quaternion orientationLeft)
	{
		m_position_right = positionRight;
		m_orientation_right = orientationRight;

		m_position_left = positionLeft;
		m_orientation_left = orientationLeft;

		timer = clock();
	}

	FPStateItem::~FPStateItem()
	{

	}

	void FPStateItem::setPositionRight(const Vector3D positionRight)
	{
		m_position_right = positionRight;
	}

	void FPStateItem::setOrientationRight(const Quaternion orientationRight)
	{
		m_orientation_right = orientationRight;
	}

	void FPStateItem::setPositionLeft(const Vector3D positionLeft)
	{
		m_position_left = positionLeft;
	}

	void FPStateItem::setOrientationLeft(const Quaternion orientationLeft)
	{
		m_orientation_left = orientationLeft;
	}

	const Vector3D FPStateItem::getPositionRight()
	{
		return m_position_right;
	}

	const Quaternion FPStateItem::getOrientationRight()
	{
		return m_orientation_right;
	}

	const Vector3D FPStateItem::getPositionLeft()
	{
		return m_position_left;
	}

	const Quaternion FPStateItem::getOrientationLeft()
	{
		return m_orientation_left;
	}

	const clock_t FPStateItem::getTimer()
	{
		return timer;
	}
}
	

