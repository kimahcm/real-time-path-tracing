#ifndef FPMESSAGEITEMQUEUE_H
#define FPMESSAGEITEMQUEUE_H

#include <pthread.h>
#include <list>

using namespace std;

namespace fpn {

	// ------------------------------------------------------------- Message Item Queue class:

	// This class handles the queues where the Messages after a render with Maxwell Fire has 
	// been performed. It is a template, so in case that in the future we won't need messages
	// but another different item, this class would continue being able to handle it

	template <typename T> class FPMessageItemQueue
	{
	private:
		list<T> m_queue;
		pthread_mutex_t m_mutex;

	public:
		FPMessageItemQueue()
		{
			pthread_mutex_init(&m_mutex, NULL);
		}

		~FPMessageItemQueue()
		{
			pthread_mutex_destroy(&m_mutex);
		}

		// ----------------------- Methods to handle FPEvent:

		void add(T item)
		{
			// Mutex acquires a pointer to the added item
			pthread_mutex_lock(&m_mutex);
			// The item is added
			m_queue.push_back(item);
			pthread_mutex_unlock(&m_mutex);
		}

		T remove()
		{
			pthread_mutex_lock(&m_mutex);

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