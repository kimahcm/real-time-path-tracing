#include "stdafx.h"
#include "FPRenderingThread.h"

namespace fpn {

	FPRenderingThread::FPRenderingThread(FPStateItemQueue<FPStateItem*>& stateItemQueue, FPMessageItemQueue<FPEvent*>& messageEventQueue)
	: m_stateItemQueue(stateItemQueue),
	  m_messageEventQueue(messageEventQueue) 
	{
		m_time = 0;
	}

	void FPRenderingThread::SetScene(char* sceneFilePath)
	{
		m_sceneFilePath = sceneFilePath;
		MaxwellFireRenderer::Instance().SetupScene(m_sceneFilePath);
	}

	void* FPRenderingThread::run() 
	{

		// Remove 1 item at a time and process it. Blocks if no items are 
		// available to process.

		for (int i = 0;; i++) {

			FPStateItem* item = (FPStateItem*)m_stateItemQueue.remove();

			Vector3D actualPositionRight = item->getPositionRight();
			Quaternion actualOrientationRight = item->getOrientationRight();

			string pathRight = "..\\..\\data\\maxwellSources\\toOculus\\images\\rightEye\\img_";
			string ext = ".png";
			bool right = true;
			
			string finalRight = pathRight + SSTR(m_time) + ext;

			MaxwellFireRenderer::Instance().UpdateCameraEuler(actualOrientationRight, right);
			Vector3D forward = MaxwellFireRenderer::Instance().GetForward(right);

			Vector3D vTo;
			vTo.x = actualPositionRight.x + forward.x;
			vTo.y = actualPositionRight.y + forward.y;
			vTo.z = actualPositionRight.z + forward.z;

			Vector3D vUp = MaxwellFireRenderer::Instance().GetUp(right);

			Cpoint from, to;
			Cvector up;

			from.assign(actualPositionRight.x, actualPositionRight.y, actualPositionRight.z);
			to.assign(vTo.x, vTo.y, vTo.z);		
			up.assign(vUp.x, vUp.y, vUp.z);

			MaxwellFireRenderer::Instance().GetRightCamera().setStep(0, from, to, up, 0.035, 8.0, false);
			MaxwellFireRenderer::Instance().GetRightCamera().setActive();
			
			clock_t reloj_1;
			clock_t reloj_2;
			reloj_1 = clock();
			int success = MaxwellFireRenderer::Instance().RenderScene(finalRight.c_str());
			reloj_2 = clock();
			cout << "El tiempo invertido en renderizar el ojo derecho ha sido: " << reloj_2 - reloj_1 << " milisegundos." << endl << endl;

			FPEvent* event = new FPEvent();

			if (success == 0)
			{
				event->setMessageRight(MessageType::RENDER_SUCCESSFUL);
				event->setImgPathRight(finalRight.c_str());
			}
			else
			{
				event->setMessageRight(MessageType::RENDER_ERROR);
				event->setImgPathRight("");

				event->setErrorScenePath(MaxwellFireRenderer::Instance().GetErrorScenePath());
			}

			Vector3D actualPositionLeft = item->getPositionLeft();
			Quaternion actualOrientationLeft = item->getOrientationLeft();

			string pathLeft = "..\\..\\data\\maxwellSources\\toOculus\\images\\leftEye\\img_";
			right = false;

			string finalLeft = pathLeft + SSTR(m_time) + ext;

			MaxwellFireRenderer::Instance().UpdateCameraEuler(actualOrientationLeft, right);
			forward = MaxwellFireRenderer::Instance().GetForward(right);

			vTo.x = actualPositionLeft.x + forward.x;
			vTo.y = actualPositionLeft.y + forward.y;
			vTo.z = actualPositionLeft.z + forward.z;

			vUp = MaxwellFireRenderer::Instance().GetUp(right);

			from.assign(actualPositionLeft.x, actualPositionLeft.y, actualPositionLeft.z);
			to.assign(vTo.x, vTo.y, vTo.z);
			up.assign(vUp.x, vUp.y, vUp.z);

			MaxwellFireRenderer::Instance().GetLeftCamera().setStep(0, from, to, up, 0.035, 8.0, false);
			MaxwellFireRenderer::Instance().GetLeftCamera().setActive();

			clock_t reloj_3;
			clock_t reloj_4;
			reloj_3 = clock();
			success = MaxwellFireRenderer::Instance().RenderScene(finalLeft.c_str());
			reloj_4 = clock();
			cout << "El tiempo invertido en renderizar el ojo izquierdo ha sido: " << reloj_4 - reloj_3 << " milisegundos." << endl << endl;

			if (success == 0)
			{
				event->setTimer(item->getTimer());
				event->setMessageLeft(MessageType::RENDER_SUCCESSFUL);
				event->setImgPathLeft(finalLeft.c_str());	
			}
			else
			{
				event->setMessageLeft(MessageType::RENDER_ERROR);
				event->setImgPathLeft("");

				event->setErrorScenePath(MaxwellFireRenderer::Instance().GetErrorScenePath());
			}

			m_messageEventQueue.add(event);

			delete item;

			m_time += 1;			
		}
		return NULL;
	}
}
