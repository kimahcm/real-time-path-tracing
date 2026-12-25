#include "stdafx.h"
#include "FPRenderingThread.h"

namespace fpn {

	FPRenderingThread::FPRenderingThread(FPStateItemQueue<FPStateItem*>& stateItemQueue, FPMessageItemQueue<FPEvent*>& messageEventQueue)
	: m_stateItemQueue(stateItemQueue),
	  m_messageEventQueue(messageEventQueue) 
	{
		// Set time to 0
		m_time = 0;
	}

	void FPRenderingThread::SetScene(char* sceneFilePath)
	{
		// Set the Maxwell Scene up
		m_sceneFilePath = sceneFilePath;
		MaxwellFireRenderer::Instance().SetupScene(m_sceneFilePath);
	}

	void* FPRenderingThread::run() 
	{

		// Remove 1 item at a time and process it. Blocks if no items are 
		// available to process.

		for (int i = 0;; i++) {

			FPStateItem* item = (FPStateItem*)m_stateItemQueue.remove();

			// Render with parameters inside "item"
			Vector3D actualPositionRight = item->getPositionRight();
			Quaternion actualOrientationRight = item->getOrientationRight();

			// Primero para la derecha y luego para la izquierda -> depende del ojo
			string pathRight = "..\\..\\data\\maxwellSources\\toOculus\\images\\rightEye\\img_";
			string ext = ".png";
			bool right = true;
			
			string finalRight = pathRight + SSTR(m_time) + ext;

			// Relación cámara <--> escena 

			MaxwellFireRenderer::Instance().UpdateCameraEuler(actualOrientationRight, right);
			Vector3D forward = MaxwellFireRenderer::Instance().GetForward(right);

			// Compute target point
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
			//MaxwellFireRenderer::Instance().GetRightCamera().setLensType(maxwellrender::LensType::TYPE_FISHEYE);
			MaxwellFireRenderer::Instance().GetRightCamera().setActive();
			
			clock_t reloj_1;
			clock_t reloj_2;
			//Activo reloj
			reloj_1 = clock();
			int success = MaxwellFireRenderer::Instance().RenderScene(finalRight.c_str());
			//Paro reloj
			reloj_2 = clock();
			cout << "El tiempo invertido en renderizar el ojo derecho ha sido: " << reloj_2 - reloj_1 << " milisegundos." << endl << endl;

			FPEvent* event = new FPEvent();

			// If success:
			if (success == 0)
			{
				event->setMessageRight(MessageType::RENDER_SUCCESSFUL);
				event->setImgPathRight(finalRight.c_str());

				//m_messageEventQueue.add(event);
			}
			else
			{
				// exception o mensaje de error?
				// --> mensaje de error

				event->setMessageRight(MessageType::RENDER_ERROR);
				event->setImgPathRight("");

				// Decirle al renderer que escriba la escena errónea --> Dos paths!!
				event->setErrorScenePath(MaxwellFireRenderer::Instance().GetErrorScenePath());
			}

			// ----------------------------------------------------- LEFT EYE -------------------------------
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
			//MaxwellFireRenderer::Instance().GetLeftCamera().setLensType(maxwellrender::LensType::TYPE_FISHEYE);
			MaxwellFireRenderer::Instance().GetLeftCamera().setActive();

			clock_t reloj_3;
			clock_t reloj_4;
			//Activo reloj
			reloj_3 = clock();
			success = MaxwellFireRenderer::Instance().RenderScene(finalLeft.c_str());
			//Paro reloj
			reloj_4 = clock();
			cout << "El tiempo invertido en renderizar el ojo izquierdo ha sido: " << reloj_4 - reloj_3 << " milisegundos." << endl << endl;

			// If success:
			if (success == 0)
			{
				event->setTimer(item->getTimer());
				event->setMessageLeft(MessageType::RENDER_SUCCESSFUL);
				event->setImgPathLeft(finalLeft.c_str());	
			}
			else
			{
				// exception o mensaje de error?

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
