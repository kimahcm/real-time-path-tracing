#include "stdafx.h"
#include "FPGenericThread.h"

namespace fpn {

	FPGenericThread::FPGenericThread() : m_tid({ 0, 0 }), m_running(0), m_detached(0)
	{

	}

	FPGenericThread::~FPGenericThread()
	{
		if (m_running == 1 && m_detached == 0) {
			pthread_detach(m_tid);
		}
		if (m_running == 1) {
			pthread_cancel(m_tid);
		}
	}

	int FPGenericThread::start()
	{
		int result = pthread_create(&m_tid, NULL, runThread, this);
		if (result == 0) {
			m_running = 1;
		}

		return result;
	}

	void* FPGenericThread::runThread(void* arg)
	{
		return ((FPGenericThread*)arg)->run();
	}

	int FPGenericThread::join()
	{
		int result = -1;
		if (m_running == 1) {
			result = pthread_join(m_tid, NULL);
			if (result == 0) {
				m_detached = 1;
			}
		}

		return result;
	}

	int FPGenericThread::detach()
	{
		int result = -1;
		if (m_running == 1 && m_detached == 0) {
			result = pthread_detach(m_tid);
			if (result == 0) {
				m_detached = 1;
			}
		}

		return result;
	}

	pthread_t FPGenericThread::self() {
		return m_tid;
	}

}

