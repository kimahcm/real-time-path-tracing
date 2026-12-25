#include "stdafx.h"

#ifdef WIN32
	#include <windows.h>
	#include <GL\glew.h>
	#include <glut.h>
	#include <ctime>

#define OVR_OS_WIN32
#elif defined(__APPLE__)
	#define OVR_OS_MAC
#else
	#define OVR_OS_LINUX

	#include <X11/Xlib.h>
	#include <GL/glx.h>
#endif

#include <OVR_CAPI_0_5_0.h>
#include <OVR_CAPI_GL.h>

#include "FPMaxwellEntity.h"
#include "FPOculusRiftEntity.h"

#include "FPRenderingThread.h"

#include "FPMessageItemQueue.h"
#include "FPStateItemQueue.h"

#include "FPEvent.h"
#include "FPStateItem.h"

#include "FPLog.h"

typedef struct {

	fpn::Vector3D position;
	fpn::Vector3D direction;
	fpn::Vector3D up;

	double aperture;					// Defined in degrees
	int screenwidth, screenheight;

} Camera;

int win_width, win_height;
float znear, zfar;
Camera camera_win;
int fullscreen = true;
float angulo_x = 0;
float angulo_y = 0;

float ejeX = 0;
float ejeZ = 0;

fpn::FPStateItemQueue<fpn::FPStateItem*> stateItemQueue;
fpn::FPMessageItemQueue<fpn::FPEvent*> messageItemQueue;

fpn::FPRenderingThread* renderingThread;

fpn::FPLog logger;

clock_t timer;

void HandleKeyboard(unsigned char key, int x, int y)
{
	switch (key) {
	case ESC:
	case 'Q':
	case 'q':
		exit(0);
		break;
	case 'f':
	case 'F':
		glutFullScreen();
		break;
	case 'r':
		ovrHmd_RecenterPose(fpn::FPOculusRiftEntity::Instance().GetRift());
		break;

	case 'w':
		ejeZ += 0.25f;
		break;
	case 's':
		ejeZ -= 0.25f;
		break;
	case 'a':
		ejeX += 0.25f;
		break;
	case 'd':
		ejeX -= 0.25f;
		break;
	case 'u':
		angulo_y += 0.5f;
		break;
	case 'p':
		angulo_y -= 0.5f;
		break;
	}
}

void HandleReshape(int w, int h)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	camera_win.screenwidth = w;
	camera_win.screenheight = h;

	win_width = w;
	win_height = h;
}

void HandleIdle()
{
	glutPostRedisplay();
}

void Init()
{
	fpn::FPOculusRiftEntity::Instance().Init();

	win_width = fpn::FPOculusRiftEntity::Instance().GetRift()->Resolution.w;
	win_height = fpn::FPOculusRiftEntity::Instance().GetRift()->Resolution.h;

	renderingThread = new fpn::FPRenderingThread(stateItemQueue, messageItemQueue);
	renderingThread->SetScene("..\\..\\data\\maxwellSources\\scenes\\cubeX.mxs");
	renderingThread->start();
}

void Display()
{
	ovrPosef pose[2];
	ovrTrackingState state = ovrHmd_GetTrackingState(fpn::FPOculusRiftEntity::Instance().GetRift(), 0);

	bool hasMoved = fpn::FPOculusRiftEntity::Instance().StateModified(state);
	if (hasMoved)
	{		
		pose[ovrEye_Left] = ovrHmd_GetHmdPosePerEye(fpn::FPOculusRiftEntity::Instance().GetRift(), ovrEye_Left);
		pose[ovrEye_Right] = ovrHmd_GetHmdPosePerEye(fpn::FPOculusRiftEntity::Instance().GetRift(), ovrEye_Right);

		fpn::Vector3D vectorRight;
		vectorRight.x = pose[ovrEye_Right].Position.x;
		vectorRight.y = pose[ovrEye_Right].Position.y;
		vectorRight.z = pose[ovrEye_Right].Position.z;

		fpn::Quaternion quatRight; 
		quatRight.s = pose[ovrEye_Right].Orientation.w;
		quatRight.ijk.x = pose[ovrEye_Right].Orientation.x;
		quatRight.ijk.y = pose[ovrEye_Right].Orientation.y;
		quatRight.ijk.z = pose[ovrEye_Right].Orientation.z;

		fpn::Vector3D vectorLeft;
		vectorLeft.x = pose[ovrEye_Left].Position.x;
		vectorLeft.y = pose[ovrEye_Left].Position.y;
		vectorLeft.z = pose[ovrEye_Left].Position.z;

		fpn::Quaternion quatLeft;
		quatLeft.s = pose[ovrEye_Left].Orientation.w;
		quatLeft.ijk.x = pose[ovrEye_Left].Orientation.x;
		quatLeft.ijk.y = pose[ovrEye_Left].Orientation.y;
		quatLeft.ijk.z = pose[ovrEye_Left].Orientation.z;

		fpn::FPStateItem* n_stateItem = new fpn::FPStateItem(vectorRight, quatRight, vectorLeft, quatLeft);
		stateItemQueue.add(n_stateItem);

		fpn::FPOculusRiftEntity::Instance().UpdateState(state);		
	}

	if (messageItemQueue.size() != 0)
	{
		fpn::FPEvent* messageEvent = (fpn::FPEvent*)messageItemQueue.remove();
		const fpn::MessageType messageRight = messageEvent->getMessageRight();
		const fpn::MessageType messageLeft = messageEvent->getMessageLeft();
		
		if ((messageRight == fpn::MessageType::RENDER_SUCCESSFUL) && (messageLeft == fpn::MessageType::RENDER_SUCCESSFUL))
		{
			const char* imgPathRight = messageEvent->getImgPathRight();
			const char* imgPathLeft = messageEvent->getImgPathLeft();

			fpn::FPOculusRiftEntity::Instance().UpdateRift(imgPathRight, imgPathLeft);

			logger.LogSucess(imgPathRight, imgPathLeft, messageEvent->getTimer());
		}
		else
		{
			if ((messageRight == fpn::MessageType::RENDER_ERROR) && (messageLeft == fpn::MessageType::RENDER_ERROR))
			{
				logger.LogFailure(messageEvent->getErrorScenePath(), 2);
			}
			else if ((messageRight == fpn::MessageType::RENDER_ERROR) && (messageLeft != fpn::MessageType::RENDER_ERROR))
			{
				logger.LogFailure(messageEvent->getErrorScenePath(), 0);
			}
			else if ((messageRight != fpn::MessageType::RENDER_ERROR) && (messageLeft == fpn::MessageType::RENDER_ERROR))
			{
				logger.LogFailure(messageEvent->getErrorScenePath(), 1);
			}			
		}
	}

	assert(glGetError() == GL_NO_ERROR);

	ovrHmd_BeginFrame(fpn::FPOculusRiftEntity::Instance().GetRift(), 0);

	for (int i = 0; i < 2; i++) {
		glBindFramebuffer(GL_FRAMEBUFFER, fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].id);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		assert(glGetError() == GL_NO_ERROR);

		ovrEyeType eye = fpn::FPOculusRiftEntity::Instance().GetRift()->EyeRenderOrder[i];

		float width = fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].renderWidth;
		float height = fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].renderHeight;

		glViewport(0, 0, width, height);

		ovrMatrix4f proj;
		proj = ovrMatrix4f_Projection(fpn::FPOculusRiftEntity::Instance().GetRift()->DefaultEyeFov[eye], 2.5f, 100.0f, true);
		glMatrixMode(GL_PROJECTION);
		// note: libovr matrices is Left Hand Side vs OpenGL Right Hand Side, thus load transposed
		glLoadTransposeMatrixf(proj.M[0]);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		fpn::Vector3D eyeOffset;
		eyeOffset.x = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.x;
		eyeOffset.y = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.y;
		eyeOffset.z = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.z;

		glTranslatef(eyeOffset.x, eyeOffset.y, eyeOffset.z);

		pose[eye] = ovrHmd_GetHmdPosePerEye(fpn::FPOculusRiftEntity::Instance().GetRift(), eye);

		ovrQuatf poseEyeOrientation = pose[eye].Orientation;
		fpn::Quaternion eyeOrientation;

		eyeOrientation.ijk.x = poseEyeOrientation.x;
		eyeOrientation.ijk.y = poseEyeOrientation.y;
		eyeOrientation.ijk.z = poseEyeOrientation.z;
		eyeOrientation.s = poseEyeOrientation.w;

		fpn::Matrix4 eyeOrientationMatrix;
		eyeOrientationMatrix = QuaternionToMatrix4(eyeOrientation);
		glMultMatrixf(eyeOrientationMatrix.m);

		fpn::Vector3D eyePosition;
		eyePosition.x = -pose[eye].Position.x;
		eyePosition.y = -pose[eye].Position.y;
		eyePosition.z = -pose[eye].Position.z;
		glTranslatef(eyePosition.x, eyePosition.y, eyePosition.z);

		float userHeight = -ovrHmd_GetFloat(fpn::FPOculusRiftEntity::Instance().GetRift(), OVR_KEY_EYE_HEIGHT, 1.65);
		glTranslatef(0, userHeight, 0);	

		float userIPD = -ovrHmd_GetFloat(fpn::FPOculusRiftEntity::Instance().GetRift(), OVR_KEY_IPD, 1.65) / 2.0f;

		if (eye == ovrEye_Left)
		{
			glTranslatef(5.0f, 0, 0);
		}
		else
		{
			glTranslatef(-5.0f, 0, 0);
		}
	}
	// after drawing both eyes into the texture render target, revert to drawing directly to the
	// display, and we call ovrHmd_EndFrame, to let the Oculus SDK draw both images properly
	// compensated for lens distortion and chromatic abberation onto the HMD screen.
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	ovrGLTexture* texture = fpn::FPOculusRiftEntity::Instance().GetRenderTargetTexture();
	ovrHmd_EndFrame(fpn::FPOculusRiftEntity::Instance().GetRift(), pose, &texture[0].Texture);

	// Workaround for the oculus sdk distortion renderer bug,
	// which uses a shader program, and doesn't restore the original binding when it's done.
	glUseProgram(0);

	assert(glGetError() == GL_NO_ERROR);
}

int main(int argc, char **argv)
{
	camera_win.screenwidth = 600;
	camera_win.screenheight = 400;
	znear = 0.5;
	zfar = 500;

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

	glutCreateWindow("Camera Rotation");
	if (fullscreen) {
		glutFullScreen();
	}

	glutDisplayFunc(Display);
	glutReshapeFunc(HandleReshape);
	glutReshapeWindow(camera_win.screenwidth, camera_win.screenheight);
	glutIdleFunc(HandleIdle);
	glutKeyboardFunc(HandleKeyboard);

	Init();

	glutMainLoop();

	return(0);
}