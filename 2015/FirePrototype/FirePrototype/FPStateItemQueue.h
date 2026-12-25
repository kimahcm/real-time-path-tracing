#ifndef FPSTATEITEMQUEUE_H
#define FPSTATEITEMQUEUE_H

#include <pthread.h>
#include <list>

using namespace std;

namespace fpn {

	// ------------------------------------------------------------- State Item Queue class:

	// This class handles the queues where the State Items are stored after movement with
	// the Rift has been detected. Everytime a State Item is added, the Rendering thread
	// will wake up, check the queue and process the latest item.

	template <typename T> class FPStateItemQueue
	{
	private:
		list<T> m_queue;
		pthread_mutex_t m_mutex;
		pthread_cond_t m_condv;

	public:
		FPStateItemQueue()
		{
			pthread_mutex_init(&m_mutex, NULL);
			pthread_cond_init(&m_condv, NULL);
		}

		~FPStateItemQueue()
		{
			pthread_mutex_destroy(&m_mutex);
			pthread_cond_destroy(&m_condv);
		}

		// ----------------------- Methods to handle FPStateItem:

		void add(T item)
		{
			// Mutex acquires a pointer to the item to be added 
			pthread_mutex_lock(&m_mutex);
			// The item is added
			m_queue.push_back(item);
			// A signal after the item has been added is sent -> all the threads that process these items will
			// wake up one by one
			pthread_cond_signal(&m_condv);
			pthread_mutex_unlock(&m_mutex);
		}

		T remove()
		{
			pthread_mutex_lock(&m_mutex);

			while (m_queue.size() == 0) {
				pthread_cond_wait(&m_condv, &m_mutex);
			}

			T item = m_queue.front();
			m_queue.pop_front();
			pthread_mutex_unlock(&m_mutex);

			return item;
		}

		int size()
		{
			pthread_mutex_lock(&m_mutex);
			int size = m_queue.size();
			pthread_mutex_unlock(&m_mutex);

			return size;
		}
	};
}


#endif