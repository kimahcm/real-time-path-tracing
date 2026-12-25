#include "stdafx.h"
#include "FPMaxwellEntity.h"

namespace fpn {

	//bool MaxwellFireRenderer::stop = false;
	MaxwellFireRenderer* MaxwellFireRenderer::m_fireRenderer = nullptr;

	MaxwellFireRenderer& MaxwellFireRenderer::Instance()
	{
		if (!m_fireRenderer)
		{
			m_fireRenderer = new MaxwellFireRenderer();
		}

		return *m_fireRenderer;
	}

	MaxwellFireRenderer::MaxwellFireRenderer()
	{
		m_time = 0;
		ext = ".mxs";

		m_scene = new MyMaxwell();
		m_cameraRightEye = new Cmaxwell::Ccamera();
		m_cameraLeftEye = new Cmaxwell::Ccamera();	

		m_licenseFilePath = "C:\\ProgramData\\Next Limit\\Maxwell\\licenses\\maxwell_license.lic";

		// Initialize camera state variables
		m_euler_cameraLeftEye.pitch = 0.0f;
		m_euler_cameraLeftEye.roll = 0.0f;
		m_euler_cameraLeftEye.yaw = 0.0f;

		m_euler_cameraLeftEye.orientation.ijk.x = 0.0f;
		m_euler_cameraLeftEye.orientation.ijk.y = 0.0f;
		m_euler_cameraLeftEye.orientation.ijk.z = 0.0f;
		m_euler_cameraLeftEye.orientation.s = 1.0f;

		m_euler_cameraRightEye.pitch = 0.0f;
		m_euler_cameraRightEye.roll = 0.0f;
		m_euler_cameraRightEye.yaw = 0.0f;

		m_euler_cameraRightEye.orientation.ijk.x = 0.0f;
		m_euler_cameraRightEye.orientation.ijk.y = 0.0f;
		m_euler_cameraRightEye.orientation.ijk.z = 0.0f;
		m_euler_cameraRightEye.orientation.s = 1.0f;
	}

	void MaxwellFireRenderer::SetupScene(const char* sceneFilePath)
	{
		byte isOk = 0;

		m_filePath = sceneFilePath;

		memset(time, 0, 9);
		memset(date, 0, 12);

		// Initialization of licensing system
		int licStatus = m_scene->initLicensing(m_licenseFilePath);
		
		if (licStatus != 0)
		{
			daGetTimeAndDate(time, date);
			printf("\n [%s %s] Bad status initlicensing = %d", date, time, licStatus);
			getche();
		}

		licStatus = m_scene->requestLicense("maxwell_node");
		if (licStatus != 0)
		{
			daGetTimeAndDate(time, date);
			printf("\n [%s %s] Bad status requestLicense = %d", date, time, licStatus);
			getche();
		}

		// Read from a MXS path
		isOk = m_scene->readMXS(sceneFilePath);
		
		daGetTimeAndDate(time, date);

		if (!isOk)
		{
			const char* lastErr = m_scene->getLastErrorString();

			if (lastErr != NULL)
			{
				printf("\n [%s %s] %s", date, time, lastErr);
				printf("\n [%s %s] Press any key 0.", date, time);
			}
			getche();
		}

		// Previo 800 x 600
		// Ahora 1024 x 1024
		*m_cameraLeftEye = m_scene->addCamera("camara1", 1, 1.0 / 500.0, 0.036, 0.024, 100, "CIRCULAR", 30, 6, 25, 1024, 1024, 1.0);
		if (m_cameraLeftEye == nullptr)
		{
			printf("Unable to set camera for left eye");
			getche();
		}

		*m_cameraRightEye = m_scene->addCamera("camara2", 1, 1.0 / 500.0, 0.036, 0.024, 100, "CIRCULAR", 30, 6, 25, 1024, 1024, 1.0);
		if (m_cameraRightEye == nullptr)
		{
			printf("Unable to set camera for right eye");
			getche();
		}
		
		printf("\n [%s %s] Scene set.", date, time);
	}

	int MaxwellFireRenderer::RenderScene(const char* imgFilePath)
	{
		byte isOk = 0;

		memset(time, 0, 9);
		memset(date, 0, 12);

		// Color depth for final image
		byte depth = (byte)8;

		m_scene->setPath("RENDER", imgFilePath, depth);
		isOk = m_scene->setRenderParameter("ENGINE", sizeof(char) * 3, "RS0");

		// No. if threads to render
		dword numThreads = 2;
		m_scene->setRenderParameter("NUM THREADS", sizeof(dword), &numThreads);

		// Desired Sampling level
		float sl = 7.0;
		isOk = m_scene->setRenderParameter("SAMPLING LEVEL", sizeof(float), &sl);

		// Interactive Mode
		// bool t = true;
		// m_scene->setInteractiveModeEnabled(t);

		// Vamos a decirle que tarde 1 segundos
		dword sec = 1;
		isOk = m_scene->setRenderParameter("STOP TIME", sizeof(dword), &sec);

		isOk = m_scene->startRender();

		if (!isOk)
		{
			const char* lastErr = m_scene->getLastErrorString();

			if (lastErr != NULL)
			{
				daGetTimeAndDate(time, date);
				printf("\n [%s %s] %s", date, time, lastErr);
			}

			// Sacar esto fuera?
			m_errorScenePath = "..\\..\\data\\errorScenes\\errorScene_";
			m_finalerrorScenePath = m_errorScenePath + SSTR(m_time) + ext;

			m_scene->writeMXS(m_finalerrorScenePath.c_str());
			m_time++;
		}
		else if (isOk)
		{
			const char* lastErr = m_scene->getLastErrorString();

			if (lastErr != NULL)
			{
				daGetTimeAndDate(time, date);
				printf("\n [%s %s] %s", date, time, lastErr);
			}

			// Sacar esto fuera?
			m_errorScenePath = "..\\..\\data\\errorScenes\\errorScene_";
			m_finalerrorScenePath = m_errorScenePath + SSTR(m_time) + ext;

			m_scene->writeMXS(m_finalerrorScenePath.c_str());
			m_time++;

			// Este return??
			return -1;
		}

		daGetTimeAndDate(time, date);
		printf("\n [%s %s] Press any key. 2\n", date, time);

		return 0;
	}

	Cmaxwell::Ccamera& MaxwellFireRenderer::GetLeftCamera()
	{
		return *m_cameraLeftEye;
	}

	Cmaxwell::Ccamera& MaxwellFireRenderer::GetRightCamera()
	{
		return *m_cameraRightEye;
	}

	void MaxwellFireRenderer::UpdateCameraEuler(Quaternion quat, bool right)
	{
		if (right == true)
		{
			// Ojo derecho
			UpdateAxisAngles(m_euler_cameraRightEye, quat);
			UpdateCameraOrientation(m_euler_cameraRightEye, quat);
		}
		else
		{
			// Ojo izquierdo
			UpdateAxisAngles(m_euler_cameraLeftEye, quat);
			UpdateCameraOrientation(m_euler_cameraLeftEye, quat);
		}
	}

	Vector3D MaxwellFireRenderer::GetForward(bool right)
	{
		Vector3D forward;

		if (right == true)
		{
			// Ojo derecho
			forward = fpn::GetForward(m_euler_cameraRightEye);
		}
		else
		{
			// Ojo izquierdo
			forward = fpn::GetForward(m_euler_cameraLeftEye);
		}

		return forward;
	}

	Vector3D MaxwellFireRenderer::GetUp(bool right)
	{
		Vector3D up;

		if (right == true)
		{
			// Ojo derecho
			up = fpn::GetUp(m_euler_cameraRightEye);
		}
		else
		{
			// Ojo izquierdo
			up = fpn::GetUp(m_euler_cameraLeftEye);
		}

		return up;
	}

	const char* MaxwellFireRenderer::GetFilePath()
	{
		return m_filePath;
	}

	const char* MaxwellFireRenderer::GetErrorScenePath()
	{
		return m_finalerrorScenePath.c_str();
	}

	MaxwellFireRenderer::~MaxwellFireRenderer()
	{
		delete m_cameraRightEye;
		delete m_cameraLeftEye;
		delete m_scene;
		delete m_fireRenderer;	
		delete m_filePath;
		delete date;
		delete time;
	}
}