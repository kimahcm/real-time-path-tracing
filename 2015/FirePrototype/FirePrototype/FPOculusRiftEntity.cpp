#include "stdafx.h"

#include <iostream>
#include <fstream>

#include "FPOculusRiftEntity.h"

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#include "../../lib/stb_image.h"
#endif

#ifndef STB_IMAGE_RESIZE_IMPLEMENTATION
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "../../lib/stb_image_resize.h"
#endif

#ifndef STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../../lib/stb_image_write.h"
#endif

namespace fpn {

	unsigned int next_pow2(unsigned int x)
	{
		x -= 1;
		x |= x >> 1;
		x |= x >> 2;
		x |= x >> 4;
		x |= x >> 8;
		x |= x >> 16;
		return x + 1;
	}

	// Perform a basic 'pixel' enlarging resample.
	bool FPOculusRiftEntity::Resample(const std::string& imgFilePath, int oldWidth, int oldHeight, int newWidth, int newHeight)
	{
		unsigned char* newData = new unsigned char[newWidth * newHeight * 4];

		m_data = stbi_load(imgFilePath.c_str(), (int*)&oldWidth, (int*)&oldHeight, NULL, 4);
		if (!m_data)
		{
			return false;
		}

		std::string newPath = imgFilePath + "_" + "001" + ".png";
	}

	int FPOculusRiftEntity::GetByteCount()
	{
		return (m_width * m_height * 3);
	}

	bool FPOculusRiftEntity::RewriteImage(const char* imgFilePath)
	{
		std::ofstream file;

		file.open(imgFilePath, std::ios::out | std::ios::binary);

		if (!file)
		{
			std::cout << "Can't open the file." << imgFilePath << std::endl;
			return false;
		}

		file.write(reinterpret_cast<char *>(m_data), (m_width * m_height * 3)*sizeof(unsigned char));

		if (file.fail())
		{
			std::cout << "Can't write the image in " << imgFilePath << std::endl;
			return false;
		}

		file.close();
	}

	FPOculusRiftEntity* FPOculusRiftEntity::m_RiftEntity = nullptr;

	FPOculusRiftEntity& FPOculusRiftEntity::Instance()
	{
		if (!m_RiftEntity)
		{
			m_RiftEntity = new FPOculusRiftEntity();
		}

		return *m_RiftEntity;
	}

	FPOculusRiftEntity::FPOculusRiftEntity()
	{
		m_state.HeadPose.ThePose.Orientation.w = 1.0f;
		m_state.HeadPose.ThePose.Orientation.x = 0.0f;
		m_state.HeadPose.ThePose.Orientation.y = 0.0f;
		m_state.HeadPose.ThePose.Orientation.z = 0.0f;

		m_state.HeadPose.ThePose.Position.x = 0.0f;
		m_state.HeadPose.ThePose.Position.x = 0.0f;
		m_state.HeadPose.ThePose.Position.x = 0.0f;
	}

	const ovrHmd FPOculusRiftEntity::GetRift()
	{
		return m_hmd;
	}

	void FPOculusRiftEntity::Init()
	{
		ovr_Initialize();
		if (!ovr_Initialize()) 
		{
			MessageBoxA(NULL, "Unable to initialize libOVR.", "", MB_OK); 
		}


		#ifdef WIN32
			glewInit();
		#endif

		if (!(m_hmd = ovrHmd_Create(0)))
		{
			fprintf(stderr, "Failed to open Oculus HMD, falling back to virtual debug HMD\n");
			if (!(m_hmd = ovrHmd_CreateDebug(ovrHmd_DK2)))
			{
				fprintf(stderr, "Failed to create virtual debug HMD\n");
			}
		}

		ovrHmd_ConfigureTracking(m_hmd, ovrTrackingCap_Orientation | ovrTrackingCap_MagYawCorrection | ovrTrackingCap_Position, 0);

		m_eyeres[0] = ovrHmd_GetFovTextureSize(m_hmd, ovrEye_Left, m_hmd->DefaultEyeFov[0], 1.0f);
		m_eyeres[1] = ovrHmd_GetFovTextureSize(m_hmd, ovrEye_Right, m_hmd->DefaultEyeFov[1], 1.0f);

		m_bufferObj[0].renderWidth = 1024 / 2;
		m_bufferObj[1].renderWidth = 1024 / 2;

		m_bufferObj[0].renderHeight = 1024;
		m_bufferObj[1].renderHeight = 1024;

		UpdateBufferObject();

		for (int i = 0; i < 2; i++) {
			m_renderTargetDescriptor[i].OGL.Header.API = ovrRenderAPI_OpenGL;
			m_renderTargetDescriptor[i].OGL.Header.TextureSize.w = m_bufferObj[i].bufferWidth;
			m_renderTargetDescriptor[i].OGL.Header.TextureSize.h = m_bufferObj[i].bufferHeight;

			m_renderTargetDescriptor[i].OGL.Header.RenderViewport.Pos.x = i == 0 ? 0 : m_bufferObj[i].renderWidth;
			m_renderTargetDescriptor[i].OGL.Header.RenderViewport.Pos.y = 0;
			m_renderTargetDescriptor[i].OGL.Header.RenderViewport.Size.w = m_bufferObj[i].renderWidth;
			m_renderTargetDescriptor[i].OGL.Header.RenderViewport.Size.h = m_bufferObj[i].renderHeight;

			m_renderTargetDescriptor[i].OGL.TexId = m_bufferObj[i].colorId;
		}

		// Fill in the ovrGLConfig structure needed by the SDK to draw our stereo pair
		// to the actual HMD display (SDK-distortion mode)
		memset(&m_openGLConfig, 0, sizeof m_openGLConfig);
		m_openGLConfig.OGL.Header.API = ovrRenderAPI_OpenGL;
		m_openGLConfig.OGL.Header.BackBufferSize.w = m_hmd->Resolution.w;
		m_openGLConfig.OGL.Header.BackBufferSize.h = m_hmd->Resolution.h;
		m_openGLConfig.OGL.Header.Multisample = 1;

		#ifdef OVR_OS_WIN32
			m_openGLConfig.OGL.Window = GetActiveWindow();
			m_openGLConfig.OGL.DC = wglGetCurrentDC();
		#elif defined(OVR_OS_LINUX)
			openGLConfig.OGL.Disp = glXGetCurrentDisplay();
		#endif

		if (m_hmd->HmdCaps & ovrHmdCap_ExtendDesktop) {
			printf("running in \"extended desktop\" mode\n");
		}
		else 
		{		
			#ifdef WIN32
			//En el modo directo de algunas versiones del SDK (desde el 0.4.x, parece ser que en el 0.5.x también...) hay un bug y hay que hacer lo siguiente:
			{
				static ovrVector3f offsets[2];
				static ovrPosef poses[2];
				ovrHmd_GetEyePoses(m_hmd, 0, offsets, poses, nullptr);
			}
				
			ovrHmd_AttachToWindow(m_hmd, m_openGLConfig.OGL.Window, 0, 0);

			#elif defined(OVR_OS_LINUX)
				ovrHmd_AttachToWindow(hmd, (void*)glXGetCurrentDrawable(), 0, 0);
			#endif

			printf("running in \"direct-hmd\" mode\n");
		}

		m_hmdCapabilities = ovrHmdCap_LowPersistence | ovrHmdCap_DynamicPrediction;
		ovrHmd_SetEnabledCaps(m_hmd, m_hmdCapabilities);

		// Configure SDK-rendering and enable chromatic abberation correction, vignetting, and
		// timewarp, which shifts the image before drawing to counter any lattency between the call
		// to ovrHmd_GetEyePose and ovrHmd_EndFrame. eyeRenderDescriptor is output parameter

		m_distortionCapabilities = ovrDistortionCap_TimeWarp | ovrDistortionCap_Overdrive;

		if (!ovrHmd_ConfigureRendering(m_hmd, &m_openGLConfig.Config, m_distortionCapabilities, m_hmd->DefaultEyeFov, m_eyeRenderDescriptor)) 
		{
			fprintf(stderr, "failed to configure distortion renderer\n");
		}

		ovrHSWDisplayState hswDisplayState;
		ovrHmd_GetHSWDisplayState(m_hmd, &hswDisplayState);

		if (hswDisplayState.Displayed)
		{
			ovrHmd_DismissHSWDisplay(m_hmd);
		}

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_LIGHTING);
		glEnable(GL_LIGHT0);
		glShadeModel(GL_SMOOTH);
		glEnable(GL_LIGHT1);
		glEnable(GL_NORMALIZE);

		glClearColor(0.1, 0.1, 0.1, 1);
	}

	const ovrTrackingState FPOculusRiftEntity::GetState()
	{
		return this->m_state;
	}

	void FPOculusRiftEntity::UpdateState(const ovrTrackingState& updateState)
	{
		m_state = updateState;
	}

	bool FPOculusRiftEntity::StateModified(const ovrTrackingState& newState)
	{
		float epsilonRot = 1.0f;
		float epsilonTrans = 0.1f;

		if (((Pround(newState.HeadPose.ThePose.Orientation.x, 0) > Pround(m_state.HeadPose.ThePose.Orientation.x, 1) + epsilonRot) || (Pround(newState.HeadPose.ThePose.Orientation.x, 0) < Pround(m_state.HeadPose.ThePose.Orientation.x, 0) - epsilonRot))
			|| ((Pround(newState.HeadPose.ThePose.Orientation.y, 0) > Pround(m_state.HeadPose.ThePose.Orientation.y, 1) + epsilonRot) || (Pround(newState.HeadPose.ThePose.Orientation.y, 0) < Pround(m_state.HeadPose.ThePose.Orientation.y, 0) - epsilonRot))
			|| ((Pround(newState.HeadPose.ThePose.Orientation.z, 0) > Pround(m_state.HeadPose.ThePose.Orientation.z, 1) + epsilonRot) || (Pround(newState.HeadPose.ThePose.Orientation.z, 0) < Pround(m_state.HeadPose.ThePose.Orientation.z, 0) - epsilonRot))
			|| ((Pround(newState.HeadPose.ThePose.Orientation.w, 0) > Pround(m_state.HeadPose.ThePose.Orientation.w, 1) + epsilonRot) || (Pround(newState.HeadPose.ThePose.Orientation.w, 0) < Pround(m_state.HeadPose.ThePose.Orientation.w, 0) - epsilonRot)))
		{
			return true;
		}
		else if (((Pround(newState.HeadPose.ThePose.Position.x, 1) > Pround(m_state.HeadPose.ThePose.Position.x, 1) + epsilonTrans) || (Pround(newState.HeadPose.ThePose.Position.x, 1) < Pround(m_state.HeadPose.ThePose.Position.x, 1) - epsilonTrans))
			|| ((Pround(newState.HeadPose.ThePose.Position.y, 1) > Pround(m_state.HeadPose.ThePose.Position.y, 1) + epsilonTrans) || (Pround(newState.HeadPose.ThePose.Position.y, 1) < Pround(m_state.HeadPose.ThePose.Position.y, 1) - epsilonTrans))
			|| ((Pround(newState.HeadPose.ThePose.Position.z, 1) > Pround(m_state.HeadPose.ThePose.Position.z, 1) + epsilonTrans) || (Pround(newState.HeadPose.ThePose.Position.z, 1) < Pround(m_state.HeadPose.ThePose.Position.z, 1) - epsilonTrans)))
		{
			return true;
		}

		return false;
	}

	void FPOculusRiftEntity::UpdateBufferObject()
	{
		for (int i = 0; i < 2; i++)
		{
			if (!m_bufferObj[i].id) {
				glGenFramebuffers(1, &m_bufferObj[i].id);
				glGenTextures(1, &m_bufferObj[i].colorId);
				glGenRenderbuffers(1, &m_bufferObj[i].depthId);

				glBindTexture(GL_TEXTURE_2D, m_bufferObj[i].colorId);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			}

			glBindFramebuffer(GL_FRAMEBUFFER, m_bufferObj[i].id);

			// OpenGL works best (or at all) with power of two textures
			// Calculate the next power of two in both dimensions and use that as a texture size
			m_bufferObj[i].bufferWidth = next_pow2(m_bufferObj[i].renderWidth);
			m_bufferObj[i].bufferHeight = next_pow2(m_bufferObj[i].renderHeight);

			glBindTexture(GL_TEXTURE_2D, m_bufferObj[i].colorId);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, m_bufferObj[i].bufferWidth, m_bufferObj[i].bufferHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
			glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, m_bufferObj[i].colorId, 0);
			glBindRenderbuffer(GL_RENDERBUFFER, m_bufferObj[i].depthId);
			glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, m_bufferObj[i].bufferWidth, m_bufferObj[i].bufferHeight);
			glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_bufferObj[i].depthId);

			if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
				fprintf(stderr, "incomplete framebuffer!\n");
			}

			glBindFramebuffer(GL_FRAMEBUFFER, 0);
			printf("created render target: %dx%d (texture size: %dx%d)\n", m_bufferObj[i].renderWidth, m_bufferObj[i].renderHeight, m_bufferObj[i].bufferWidth, m_bufferObj[i].bufferHeight);
		}
	}

	ovrEyeRenderDesc FPOculusRiftEntity::GetEyeRenderDescriptor(int eye)
	{
		return m_eyeRenderDescriptor[eye];
	}

	ovrGLTexture* FPOculusRiftEntity::GetRenderTargetTexture()
	{
		return m_renderTargetDescriptor;
	}

	const FBO* FPOculusRiftEntity::GetBufferObject() const
	{
		return m_bufferObj;
	}

	void FPOculusRiftEntity::UpdateRift(const char* imgPathRight, const char* imgPathLeft)
	{
		bool resample, rewrite;
		unsigned int texIdRight, texIdLeft;
		for (int i = 0; i < 2; i++)
		{
			m_bufferObj[i].bufferWidth = next_pow2(m_bufferObj[i].renderWidth);
			m_bufferObj[i].bufferHeight = next_pow2(m_bufferObj[i].renderHeight);
			if (i == 0)
			{
				texIdRight = ConvertToGLTexture(imgPathRight, m_bufferObj[i].bufferWidth, m_bufferObj[i].bufferHeight);				
			}
			else
			{
				texIdLeft = ConvertToGLTexture(imgPathLeft, m_bufferObj[i].bufferWidth, m_bufferObj[i].bufferHeight);				
			}
		}

		m_bufferObj[0].colorId = texIdRight;
		m_renderTargetDescriptor[0].OGL.TexId = m_bufferObj[0].colorId;	
		m_bufferObj[1].colorId = texIdLeft;
		m_renderTargetDescriptor[1].OGL.TexId = m_bufferObj[1].colorId;
	}

	unsigned int FPOculusRiftEntity::ConvertToGLTexture(std::string imgPath, int width, int height)
	{
		unsigned int texId;
		unsigned char* imagen;
		imagen = stbi_load(imgPath.c_str(), (int*)&width, (int*)&height, NULL, 4);
		if (!imagen)
		{
			return 0;
		}

		// Invert buffer coordinates
		int linewidth = width * 4;
		unsigned char* newBuffer = (unsigned char*)malloc(width*height * 4);
		for (int i = 0; i < height; i++)
		{
			memcpy(&newBuffer[(height - i - 1)*linewidth], &imagen[i*linewidth], linewidth);
		}

		glGenTextures(1, &texId);
		glBindTexture(GL_TEXTURE_2D, texId);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, newBuffer);

		return texId;
	}

	void FPOculusRiftEntity::DrawLoadingHud(const char* hudImgPath)
	{
		GLfloat fullambient[4] = { 1.0, 1.0, 1.0, 1.0 };
		GLfloat position[4] = { 0.0, 10.0, 0.0, 0.0 };
		GLfloat ambient[4] = { 1.0, 1.0, 1.0, 1.0 };
		GLfloat diffuse[4] = { 1.0, 1.0, 1.0, 1.0 };
		GLfloat specular[4] = { 0.0, 0.0, 0.0, 1.0 };

		glLightModelfv(GL_LIGHT_MODEL_AMBIENT, fullambient);
		glLightfv(GL_LIGHT0, GL_POSITION, position);
		glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
		glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
		glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

		if (!m_hud)
		{
		}

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();

		glBindTexture(GL_TEXTURE_2D, m_hud);
		glEnable(GL_TEXTURE_2D);

		glScalef(2.f, 2.f, -10.f);

		glBegin(GL_QUADS);
		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);
		glEnd();

		glDisable(GL_TEXTURE_2D);		
		glPopMatrix();
	}

	void FPOculusRiftEntity::dibujaCubo(float sx, float sy, float sz)
	{
		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();

		glScalef(sx, sy, sz);		//Escalamos la matriz para no tener que estar modificando las coordenadas de los vértices

		glBegin(GL_QUADS);

		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		glColor3f(0.5f, 0.5f, 0.0f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	glColor3f(0.5f, 0.5f, 0.0f);

		glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, 1.0f);	glColor3f(0.45f, 0.3f, 0.1f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	glColor3f(0.45f, 0.3f, 0.1f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	glColor3f(0.45f, 0.3f, 0.1f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, 1.0f);		glColor3f(0.45f, 0.3f, 0.1f);

		glTexCoord2f(0.0f, 0.0f); glVertex3f(1.0f, -1.0f, -1.0f);	glColor3f(0.2f, 0.3f, 0.4f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	glColor3f(0.2f, 0.3f, 0.4f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	glColor3f(0.2f, 0.3f, 0.4f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(1.0f, 1.0f, -1.0f);	glColor3f(0.2f, 0.3f, 0.4f);

		glTexCoord2f(0.0f, 0.0f); glVertex3f(-1.0f, -1.0f, -1.0f);	glColor3f(0.6f, 0.1f, 0.4f);
		glTexCoord2f(1.0f, 0.0f); glVertex3f(-1.0f, -1.0f, 1.0f);	glColor3f(0.6f, 0.1f, 0.4f);
		glTexCoord2f(1.0f, 1.0f); glVertex3f(-1.0f, 1.0f, 1.0f);	glColor3f(0.6f, 0.1f, 0.4f);
		glTexCoord2f(0.0f, 1.0f); glVertex3f(-1.0f, 1.0f, -1.0f);	glColor3f(0.6f, 0.1f, 0.4f);

		glEnd();

		glPopMatrix();
	}

	FPOculusRiftEntity::~FPOculusRiftEntity()
	{
		delete m_RiftEntity;
	}

}

	

