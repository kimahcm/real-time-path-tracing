#ifndef FPRENDERINGTHREAD_H
#define FPRENDERINGTHREAD_H

#include "FPGenericThread.h"
#include "FPStateItemQueue.h"
#include "FPMessageItemQueue.h"
#include "FPStateItem.h"
#include "FPEvent.h"

#include <maxwell.h>
#include <maxwellrender.h>

#include "FPMaxwellEntity.h"

#include <iostream>
#include <sstream>
#include <ctime>

#define SSTR( x ) dynamic_cast< std::ostringstream & >( \
        ( std::ostringstream() << std::dec << x ) ).str()

namespace fpn {

	// Esta thread recibe la escena de maxwell, las cámaras y un objeto de estado cada vez
	// ------------------------------------------------------------- Rendering Thread class:

	// This class handles the Rendering thread to render in Maxwell Fire with the State
	// Items that will be sent from the main thread. 

	class FPRenderingThread : public FPGenericThread
	{
	private:
		FPStateItemQueue<FPStateItem*>& m_stateItemQueue;
		FPMessageItemQueue<FPEvent*>& m_messageEventQueue;

		const char* m_sceneFilePath;
		int m_time;

	public:
		FPRenderingThread(FPStateItemQueue<FPStateItem*>& stateItemQueue, FPMessageItemQueue<FPEvent*>& messageEventQueue);
			
		void SetScene(char* sceneFilePath);
		void* run();
	};
}

#endif