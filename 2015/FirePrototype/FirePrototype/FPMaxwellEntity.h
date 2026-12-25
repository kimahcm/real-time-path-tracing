#ifndef FPMAXWELLENTITY_H
#define FPMAXWELLENTITY_H

#include "FPCamera.h"
#include "FPMaxwellSource.h"

#include <iostream>
#include <sstream>

#define SSTR( x ) dynamic_cast< std::ostringstream & >( \
        ( std::ostringstream() << std::dec << x ) ).str()

namespace fpn {



	// -------------------------- Singleton defined class -> Only One Scene and MaxwellFire renderer can exist
	class MaxwellFireRenderer {		
	private:
		static MaxwellFireRenderer* m_fireRenderer;

		MyMaxwell* m_scene;
		Cmaxwell::Ccamera* m_cameraLeftEye;
		Cmaxwell::Ccamera* m_cameraRightEye;

		// To manage cameras we need to handle certain rotation information
		CameraEuler m_euler_cameraLeftEye;
		CameraEuler m_euler_cameraRightEye;

		const char* m_filePath;
		const char* m_licenseFilePath;

		char time[9];
		char date[12];

		int m_time;
		std::string m_errorScenePath;
		string ext;
		std::string m_finalerrorScenePath;

	protected:
		MaxwellFireRenderer();
		~MaxwellFireRenderer();

	public:
		static MaxwellFireRenderer& Instance();

		Cmaxwell::Ccamera& GetLeftCamera();
		Cmaxwell::Ccamera& GetRightCamera();

		void UpdateCameraEuler(Quaternion quat, bool right);
		Vector3D GetForward(bool right);
		Vector3D GetUp(bool right);

		const char* GetFilePath();
		const char* GetErrorScenePath();

		void SetupScene(const char* sceneFilePath);
		int RenderScene(const char* imgFilePath);
	};
}

#endif