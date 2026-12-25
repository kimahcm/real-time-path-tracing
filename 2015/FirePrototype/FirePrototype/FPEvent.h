#ifndef FPEVENT_H
#define FPEVENT_H

#include <string>

#include <OVR_CAPI.h>
#include <ctime>

namespace fpn {

	// ------------------------------------------------------------- Message Event class:

	// This class handles the messages sent from the Rendering thread to the main thread, 
	// which should be in charge of rendering to the Rift.
	// It should send either an "Update" message to tell the main thread to change textures
	// or an "Error" message, with all the pertinent information related to it.

	enum MessageType
	{
		RENDER_SUCCESSFUL,
		RENDER_ERROR
	};

	class FPEvent
	{
	private:
		MessageType m_message_right;
		std::string m_imgPath_right;

		MessageType m_message_left;
		std::string m_imgPath_left;

		const char* m_errorScenePath;

		clock_t timer;
	public:
		FPEvent();
		~FPEvent();

		void setMessageRight(const MessageType);
		void setImgPathRight(const char* imgPathRight);

		void setMessageLeft(const MessageType);
		void setImgPathLeft(const char* imgPathLeft);

		void setErrorScenePath(const char* errorScenePath);

		const MessageType getMessageRight();
		const char* getImgPathRight();

		const MessageType getMessageLeft();
		const char* getImgPathLeft();

		const char* getErrorScenePath();

		const clock_t getTimer();
		const void setTimer(clock_t timer);
	};

}

#endif

