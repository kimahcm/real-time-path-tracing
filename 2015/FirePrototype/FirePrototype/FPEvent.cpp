#include "stdafx.h"
#include "FPEvent.h"

namespace fpn {

	FPEvent::FPEvent()
	{
	
	}

	FPEvent::~FPEvent()
	{

	}

	void FPEvent::setMessageRight(const MessageType messageRight)
	{
		m_message_right = messageRight;
	}

	void FPEvent::setImgPathRight(const char* imgPathRight)
	{
		m_imgPath_right = imgPathRight;
	}

	void FPEvent::setMessageLeft(const MessageType messageLeft)
	{
		m_message_left = messageLeft;
	}

	void FPEvent::setImgPathLeft(const char* imgPathLeft)
	{
		m_imgPath_left = imgPathLeft;
	}

	void FPEvent::setErrorScenePath(const char* errorScenePath)
	{
		m_errorScenePath = errorScenePath;
	}

	const MessageType FPEvent::getMessageRight()
	{
		return m_message_right;
	}

	const char* FPEvent::getImgPathRight()
	{
		return m_imgPath_right.c_str();
	}

	const MessageType FPEvent::getMessageLeft()
	{
		return m_message_left;
	}

	const char* FPEvent::getImgPathLeft()
	{
		return m_imgPath_left.c_str();
	}

	const char* FPEvent::getErrorScenePath()
	{
		return m_errorScenePath;
	}

	const clock_t FPEvent::getTimer()
	{
		return this->timer;
	}

	const void FPEvent::setTimer(clock_t timer)
	{
		this->timer = timer;
	}
}

