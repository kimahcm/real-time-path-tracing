#ifndef FPGENERICTHREAD_H
#define FPGENERICTHREAD_H

#include <pthread.h>

namespace fpn {
	class FPGenericThread
	{
	private:
		pthread_t  m_tid;
		int        m_running;
		int        m_detached;

	public:
		FPGenericThread();
		virtual ~FPGenericThread();

		int start();
		int join();
		int detach();
		pthread_t self();

		static void* runThread(void* arg);
		virtual void* run() = 0;
	};
}


#endif

