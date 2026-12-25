#ifndef FPOCULUSRIFTENTITY_H
#define FPOCULUSRIFTENTITY_H

#ifdef WIN32
#include <windows.h>
#include <GL\glew.h>
#include <glut.h>
#endif

#include <OVR_CAPI_0_5_0.h>
#include <OVR_CAPI_GL.h>

#include <string>

#include "math3d.h"
#include "FPMaxwellEntity.h"

namespace fpn {

	typedef struct {

		unsigned int id;
		unsigned int colorId;
		unsigned int depthId;
		int renderWidth;
		int renderHeight;
		int bufferWidth;
		int bufferHeight;

	} FBO;

	unsigned int next_pow2(unsigned int x);

	class FPOculusRiftEntity
	{
	private:

		static FPOculusRiftEntity* m_RiftEntity;

		ovrHmd m_hmd;

		FBO m_bufferObj[2];
		ovrSizei m_eyeres[2];
		ovrEyeRenderDesc m_eyeRenderDescriptor[2];
		ovrGLTexture m_renderTargetDescriptor[2];
		union ovrGLConfig m_openGLConfig;
		unsigned int m_distortionCapabilities;
		unsigned int m_hmdCapabilities;

		// Tracking state
		ovrTrackingState m_state;

		// HUD
		unsigned int m_hud;

		// Imaging
		int m_width;
		int m_height;
		unsigned char* m_data;

	protected:
		FPOculusRiftEntity();
		~FPOculusRiftEntity();

	public:
		static FPOculusRiftEntity& Instance();

		void Init();

		const ovrHmd GetRift();
		ovrEyeRenderDesc GetEyeRenderDescriptor(int eye);
		ovrGLTexture* GetRenderTargetTexture();

		const ovrTrackingState GetState();
		void UpdateState(const ovrTrackingState& updateState);
		bool StateModified(const ovrTrackingState& newState);

		const FBO* GetBufferObject() const;
		/* updateBufferObject creates (and/or resizes) the render target used to draw the two stero views */
		void UpdateBufferObject();
		void UpdateRift(const char* imgPathRight, const char* imgPathLeft);

		// ancho:800 x alto:600
		unsigned int ConvertToGLTexture(std::string imgPath, int width, int height);

		//HUD ancho:200 x alto:100
		void DrawLoadingHud(const char* hudImgPath);
		void dibujaCubo(float sx, float sy, float sz);

		// Imaging
		bool Resample(const std::string&, int oldWidth, int oldHeight, int newWidth, int newHeight);
		int GetByteCount();
		bool RewriteImage(const char* imgFilePath);
	};

}
	
#endif


