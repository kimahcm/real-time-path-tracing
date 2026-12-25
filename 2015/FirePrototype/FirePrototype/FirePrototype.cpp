// FirePrototype.cpp : Defines the entry point for the console application.
//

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

// ----- Var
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

//Movimientos
float ejeX = 0;
float ejeZ = 0;

// Queues
fpn::FPStateItemQueue<fpn::FPStateItem*> stateItemQueue;
fpn::FPMessageItemQueue<fpn::FPEvent*> messageItemQueue;

// Threads
fpn::FPRenderingThread* renderingThread;

// Logger
fpn::FPLog logger;

// Time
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
		// allow the user to recenter by pressing space
		ovrHmd_RecenterPose(fpn::FPOculusRiftEntity::Instance().GetRift());
		break;

		/*
	case 'v':
		distortionCapabilities ^= ovrDistortionCap_Vignette;
		printf("Vignette: %s\n", distortionCapabilities & ovrDistortionCap_Vignette ? "on" : "off");
		ovrHmd_ConfigureRendering(fpn::FPOculusRiftEntity::Instance().GetRift(), &openGLConfig.Config, distortionCapabilities, hmd->DefaultEyeFov, eyeRenderDescriptor);
		break;

	case 't':
		distortionCapabilities ^= ovrDistortionCap_TimeWarp;
		printf("Time-warp: %s\n", distortionCapabilities & ovrDistortionCap_TimeWarp ? "on" : "off");
		ovrHmd_ConfigureRendering(hmd, &openGLConfig.Config, distortionCapabilities, hmd->DefaultEyeFov, eyeRenderDescriptor);
		break;

	case 'o':
		distortionCapabilities ^= ovrDistortionCap_Overdrive;
		printf("OLED over-drive: %s\n", distortionCapabilities & ovrDistortionCap_Overdrive ? "on" : "off");
		ovrHmd_ConfigureRendering(hmd, &openGLConfig.Config, distortionCapabilities, hmd->DefaultEyeFov, eyeRenderDescriptor);
		break;

	case 'l':
		hmdCapabilities ^= ovrHmdCap_LowPersistence;
		printf("Low-persistence display: %s\n", hmdCapabilities & ovrHmdCap_LowPersistence ? "on" : "off");
		ovrHmd_SetEnabledCaps(hmd, hmdCapabilities);
		break;
		*/

		//Moverse
	case 'w':
		//Moverse hacia delante en el eje Z
		ejeZ += 0.25f;
		break;
	case 's':
		//Moverse hacia detrás en el eje Z
		ejeZ -= 0.25f;
		break;
	case 'a':
		//Moverse hacia la izquierda en el eje X
		ejeX += 0.25f;
		break;
	case 'd':
		//Moverse hacia la derecha en el eje X
		ejeX -= 0.25f;
		break;
	case 'u':
		angulo_y += 0.5f;
		//angulo_y += 0.1f*dif_y;
		break;
	case 'p':
		angulo_y -= 0.5f;
		//angulo_y += 0.1f*dif_y;
		break;
	}
}

//void HandleMouseMotion(int x, int y);
//void HandleMousePassiveMotion(int x, int y);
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
	//    rotateangle += rotatespeed;
	glutPostRedisplay();
}

/*
void reshape(int x, int y)
{
	win_width = x;
	win_height = y;
}*/

void Init()
{
	// Prepare Rift
	fpn::FPOculusRiftEntity::Instance().Init();

	win_width = fpn::FPOculusRiftEntity::Instance().GetRift()->Resolution.w;
	win_height = fpn::FPOculusRiftEntity::Instance().GetRift()->Resolution.h;

	// Copy buffer object
	//fboCopy = fpn::FPOculusRiftEntity::Instance().CloneBufferObject();

	// Prepare Rendering Thread and Maxwell Scene

	// Habitacion
	// "..\\..\\data\\maxwellSources\\scenes\\Habitacion\\PruebaHab.mxs"
	// Triangulo
	// "..\\..\\data\\maxwellSources\\scenes\\prueba_triangulo.mxs"
	// Esferas
	// "..\\..\\data\\maxwellSources\\scenes\\esferas.mxs"
	// Esferas pequeñas
	// "..\\..\\data\\maxwellSources\\scenes\\esferasPequenas.mxs"
	// Esferas muy pequeñas
	// "..\\..\\data\\maxwellSources\\scenes\\esferasMuyPequenas.mxs"
	// Cubo Juan
	// "..\\..\\data\\maxwellSources\\scenes\\cubeX.mxs"

	renderingThread = new fpn::FPRenderingThread(stateItemQueue, messageItemQueue);
	renderingThread->SetScene("..\\..\\data\\maxwellSources\\scenes\\cubeX.mxs");
	renderingThread->start();
}

void Display()
{
	ovrPosef pose[2];
	ovrTrackingState state = ovrHmd_GetTrackingState(fpn::FPOculusRiftEntity::Instance().GetRift(), 0);

	// Detectar si nos hemos movido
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

	// Check message queue
	if (messageItemQueue.size() != 0)
	{
		fpn::FPEvent* messageEvent = (fpn::FPEvent*)messageItemQueue.remove();
		const fpn::MessageType messageRight = messageEvent->getMessageRight();
		const fpn::MessageType messageLeft = messageEvent->getMessageLeft();
		
		if ((messageRight == fpn::MessageType::RENDER_SUCCESSFUL) && (messageLeft == fpn::MessageType::RENDER_SUCCESSFUL))
		{
			// Update FBO --> necesito los paths
			const char* imgPathRight = messageEvent->getImgPathRight();
			const char* imgPathLeft = messageEvent->getImgPathLeft();

			fpn::FPOculusRiftEntity::Instance().UpdateRift(imgPathRight, imgPathLeft);
			// cout << "El tiempo invertido en actualizar Oculus ha sido: " << messageEvent->getTimer() << " milisegundos";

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
	
	// Para hacer un display del HUD lo podemos hacer por separado --> dos glViewports
	for (int i = 0; i < 2; i++) {

		// Me voy a hacer una camara Euler para debugar
		//fpn::CameraEuler camTest;

		// Set texture render target
		glBindFramebuffer(GL_FRAMEBUFFER, fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].id);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		assert(glGetError() == GL_NO_ERROR);

		// El nuevo SDK coge mal el orden???? --> coge primero el derecho!!
		ovrEyeType eye = fpn::FPOculusRiftEntity::Instance().GetRift()->EyeRenderOrder[i];
		//ovrHmd_GetEyePoses(hmd, i, &offset_hmdToEye, &headPose[eye], &state);	

		// TODO
		// viewport
		// left half is left eye (0, 0, width/2, height)
		// right half is right eye (width/2, 0, width/2, height)

		//float x = win_width / 2;
		//float y = 0;
		float width = fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].renderWidth;	//Ya no divido entre 2
		float height = fpn::FPOculusRiftEntity::Instance().GetBufferObject()[i].renderHeight;

		/*
		// Que pasa con los viewports????? --> a lo mejor se arregla con los giros??
		if (eye == ovrEye_Left)
		{
			glViewport(0, 0, width/2, height);
		}
		else
		{
			glViewport(width/2, 0, width/2, height);
		}*/

		// Que si es estereoscópico el viewport es todo para cada FBO!!! --> cuidado que si no son imágenes hay que manejar las matrices que estamos obteniendo
		glViewport(0, 0, width, height);

		// TODO
		// projection
		// use matrix supplied by the oculus SDK at ovrMatrix4f_Projection for this eye

		ovrMatrix4f proj;
		proj = ovrMatrix4f_Projection(fpn::FPOculusRiftEntity::Instance().GetRift()->DefaultEyeFov[eye], 2.5f, 100.0f, true);
		glMatrixMode(GL_PROJECTION);
		// note: libovr matrices is Left Hand Side vs OpenGL Right Hand Side, thus load transposed
		//glLoadMatrixf(proj.M[0]);
		glLoadTransposeMatrixf(proj.M[0]);

		glMatrixMode(GL_MODELVIEW);
		glLoadIdentity();

		// -- view/Camera transformation --
		// construct a view matrix by combining all the information provided by the oculus

		// Esto sólo una función
		fpn::Vector3D eyeOffset;
		eyeOffset.x = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.x;
		eyeOffset.y = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.y;
		eyeOffset.z = fpn::FPOculusRiftEntity::Instance().GetEyeRenderDescriptor(eye).HmdToEyeViewOffset.z;

		glTranslatef(eyeOffset.x, eyeOffset.y, eyeOffset.z);

		pose[eye] = ovrHmd_GetHmdPosePerEye(fpn::FPOculusRiftEntity::Instance().GetRift(), eye);

		// TODO use QuaternionToMatrix to convert Quaternion orientation to matrix, then multiply current View matrix
		ovrQuatf poseEyeOrientation = pose[eye].Orientation;
		fpn::Quaternion eyeOrientation;

		//Pasar los valores del cuaternión obtenido de Oculus a nuestro cuaternión
		//eyeOrientation.ijk.x = -poseEyeOrientation.x;
		//eyeOrientation.ijk.y = -poseEyeOrientation.y;
		//eyeOrientation.ijk.z = -poseEyeOrientation.z;

		// Vale pues resulta que con dos ojos NO hay que poner el signo menos -> tengo que estudiar esto
		eyeOrientation.ijk.x = poseEyeOrientation.x;
		eyeOrientation.ijk.y = poseEyeOrientation.y;
		eyeOrientation.ijk.z = poseEyeOrientation.z;
		eyeOrientation.s = poseEyeOrientation.w;

		//camTest.orientation = eyeOrientation;

		//fpn::Vector3D forwardTest;
		//forwardTest = fpn::GetForward(camTest);

		//fpn::Vector3D upTest;
		//upTest = fpn::GetUp(camTest);

		//Ejes con el ratón
		//fpn::Vector3D ejeX_m;
		//ejeX_m.x = 1.0f;
		//ejeX_m.y = 0.0f;
		//ejeX_m.z = 0.0f;

		//fpn::Quaternion gX;
		//gX = QuaternionFromAngleAxis(angulo_x, ejeX_m);

		//Ejes con el ratón
		//fpn::Vector3D ejeY_m;
		//ejeY_m.x = 0.0f;
		//ejeY_m.y = 1.0f;
		//ejeY_m.z = 0.0f;

		//fpn::Quaternion gZ;
		//gZ = QuaternionFromAngleAxis(angulo_y, ejeY_m);

		//gX = Multiply(gZ, gX);
		//eyeOrientation = Multiply(eyeOrientation, gX);

		/*
		//Intento de giro -> Con respecto al eje Y
		fpn::Vector3D ejeY;
		ejeY.x = 0.0f;
		ejeY.y = 1.0f;
		ejeY.z = 0.0f;
		fpn::Quaternion pruebaY = QuaternionFromAngleAxis(anguloY, ejeY);
		pruebaY = Multiply(pruebaY, eyeOrientation);
		*/

		/*
		Vector3D ejeX;
		ejeX.x = 1.0f;
		ejeX.y = 0.0f;
		ejeX.z = 0.0f;
		Quaternion pruebaX = QuaternionFromAngleAxis(anguloX, ejeX);
		pruebaX = Multiply(pruebaX, eyeOrientation);
		*/

		//pruebaX = Multiply(pruebaX, pruebaY);

		//Convertimos el cuaternión en matriz 4x4
		fpn::Matrix4 eyeOrientationMatrix;
		eyeOrientationMatrix = QuaternionToMatrix4(eyeOrientation);
		//eyeOrientationMatrix = QuaternionToMatrix4(pruebaY);
		glMultMatrixf(eyeOrientationMatrix.m);

		fpn::Vector3D eyePosition;
		//A la posición hay que sumarle los movimientos
		eyePosition.x = -pose[eye].Position.x;
		eyePosition.y = -pose[eye].Position.y;
		eyePosition.z = -pose[eye].Position.z;
		glTranslatef(eyePosition.x, eyePosition.y, eyePosition.z);

		float userHeight = -ovrHmd_GetFloat(fpn::FPOculusRiftEntity::Instance().GetRift(), OVR_KEY_EYE_HEIGHT, 1.65);
		glTranslatef(0, userHeight, 0);	

		float userIPD = -ovrHmd_GetFloat(fpn::FPOculusRiftEntity::Instance().GetRift(), OVR_KEY_IPD, 1.65) / 2.0f;

		// Ahora hay que volver a moverla
		if (eye == ovrEye_Left)
		{
			// Izquierdo mover a la derecha
			glTranslatef(5.0f, 0, 0);
		}
		else
		{
			// Derecho mover a la izquierda
			glTranslatef(-5.0f, 0, 0);
		}

		//fpn::FPOculusRiftEntity::Instance().DrawLoadingHud("..\\..\\data\\imgs\\hud\\loading_hud_200x100.png");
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

	// Initialize GLUT
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

	glutCreateWindow("Camera Rotation");
	if (fullscreen) {
		glutFullScreen();
	}

	glutDisplayFunc(Display);	// glut lo "guarda"
	glutReshapeFunc(HandleReshape);
	glutReshapeWindow(camera_win.screenwidth, camera_win.screenheight);
	glutIdleFunc(HandleIdle);
	glutKeyboardFunc(HandleKeyboard);
	//glutMotionFunc(HandleMouseMotion);
	//glutPassiveMotionFunc(HandleMousePassiveMotion);

	// Initialize elements
	Init();

	glutMainLoop();

	return(0);
}