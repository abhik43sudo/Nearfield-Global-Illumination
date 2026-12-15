//Header Files
#include <windows.h>
#include <windowsx.h> // for GET_X_LPARAM GET_Y_LAPARAM
#include <iostream>
#include <stdio.h>
#include <gl/glew.h> // IMPORTANT : THIS FILE MUST BE INCLUDED BEFORE <gl/GL.h >  & <gl/GLU.h>
#include <gl/GL.h>
#include <math.h>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <algorithm> ///< for std::max()
#include "Camera.h"

#include "anttweakbar.h"

// following sequence is important
#include "uf/maths.h"
#include "uf/vmath.h"
#include "uf/utilheader.h"
#include "uf/utility.h"
#include "uf/loadshader.h"
#include "uf/ddsloader.h"
#include "uf/objloader.h"
#include "uf/glerror.h"
#include "uf/emptytexture.h"
#include "uf/coutmethods.h"

#include "uf/timemanager.h"
#include "uf/timerquery.h"

#include "uf/atlasrenderer.h"
#include "uf/pixels.h"
#include "uf/quad.h"
#include "uf/texturepool.h"
#include "uf/bitmask.h"
#include "uf/voxelcamera.h"
#include "uf/prevoxelizationdata.h"
#include "uf/voxelization.h"
#include "uf/tilemap.h"
#include "uf/pointlight.h"
#include "uf/spotlight.h"
#include "uf/fboutil.h"
#include "uf/spotmaprenderer.h"
#include "uf/depthvisualization.h"
#include "uf/mipmaprenderer.h"
#include "uf/voxelvisualization.h"
#include "uf/envmap.h"
#include "uf/cone.h"
#include "uf/shaderpool.h"
#include "uf/gbuffer.h"
#include "uf/tonemapping.h"
#include "uf/sampling.h"
#include "uf/indirectlight-compute.h"
#include "uf/indirectlight-original.h"
#include "uf/indirectlight-texarray.h"
#include "uf/filter.h"

#include "uf/sampler.h"
#include "uf/image.h"
#include "uf/font.h"

#include "uf/anttweakbar.h"



//Linking with Opengl Library (This is for linker)
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "winmm.lib") // for GetTime

//Macros
#define WIN_WIDTH 2560
#define WIN_HEIGHT 1080



// global Variable declarations
bool gbFullscreen 		= false;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev 	= { sizeof(WINDOWPLACEMENT) };
HWND ghwnd 				= NULL;
HDC ghdc 				= NULL;
HGLRC ghrc 				= NULL;
bool gbActiveWindow 	= false;


GLenum result;

GLfloat rAngle;

GLint level; // current mipmap level

GLint toneMap;

GLint mIndex;

GLuint mNumRaysCount;	// R
GLuint mRadiusCount;    // D
GLuint mNumStepsCount;	// S
GLuint mEnvMapBrightnessCount; // B
GLuint mSpreadCount;

GLuint mXKeyPressed;
GLuint mYKeyPressed;
GLuint mZKeyPressed;

GLuint mChangePosition;
GLuint mChangeAngle;
GLuint mChangeLightColor;
GLuint mOrbitTheLight;

GLuint mStockTexture;

GLuint mCurrentPointLightIndex;

GLuint zeroKeyIsPressed;

unsigned int mCurrentLightType;


static PointLightData  tPoint;
static SceneLightData  tScene;

//Function declaration
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

//Main Function - WinMain()
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
	// function declarations
	int  initialize(void);
	void display(void);
	void update(void);
	void uninitialize(void);

	// variable declarations
	WNDCLASSEX wndClass;
	HWND hwnd;
	MSG msg;
	TCHAR szAppName[] = TEXT("MyApp");
	bool bDone = false;
	int iRet = 0;

	if (fopen_s(&gpFile, "Log.txt", "w") != 0)
	{
		MessageBox(NULL, 
			TEXT("Log File Can not be Created"), 
			TEXT("Error"), MB_OK | MB_TOPMOST | MB_ICONSTOP);
		exit(0);
	}
	else
	{
		//fprintf(gpFile, "Log file is Sucessfully created \n");
	}

	// code
	// initialization of WNDCLASSEX
	wndClass.cbSize 		= sizeof(WNDCLASSEX);
	wndClass.style 			= CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wndClass.cbClsExtra 	= 0;
	wndClass.cbWndExtra 	= 0;
	wndClass.lpfnWndProc 	= WndProc;
	wndClass.hInstance 		= hInstance;
	wndClass.hIcon 			= LoadIcon(NULL, IDI_APPLICATION);
	wndClass.hCursor 		= LoadCursor(NULL, IDC_ARROW);
	wndClass.hbrBackground 	= (HBRUSH)GetStockObject(BLACK_BRUSH);
	wndClass.lpszClassName 	= szAppName;
	wndClass.lpszMenuName 	= NULL;
	wndClass.hIconSm		= LoadIcon(NULL, IDI_APPLICATION);

	// register above class
	RegisterClassEx(&wndClass);

	// get mid point dimensions
	int screenX = ((GetSystemMetrics(SM_CXSCREEN)/2) - (WIN_WIDTH  / 2));
	int screenY = ((GetSystemMetrics(SM_CYSCREEN)/2) - (WIN_HEIGHT / 2));

	// create windowex
	hwnd = CreateWindowEx(WS_EX_APPWINDOW,
		szAppName,
		TEXT("VGI : Indirect Light : Point Spot Light Version : Tiled Map Shadows"),
		WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
		screenX,
		screenY,
		WIN_WIDTH,
		WIN_HEIGHT,
		NULL,
		NULL,
		hInstance,
		NULL);

	ghwnd = hwnd;

	iRet = initialize(); // here we should check the value of iRet for errors

	if (iRet == -1)
	{
		fprintf(gpFile, "ChoosePixelFormat() failed\n");
		DestroyWindow(hwnd);
		exit(0);
	}
	else if (iRet == -2)
	{
		fprintf(gpFile, "SetPixelFormat() failed\n");
		DestroyWindow(hwnd);
		exit(0);
	}
	else if (iRet == -3)
	{
		fprintf(gpFile, "wglCreateContext() failed\n");
		DestroyWindow(hwnd);
		exit(0);
	}
	else if (iRet == -4)
	{
		fprintf(gpFile, "wglMakeCurrentContext() failed\n");
		DestroyWindow(hwnd);
		exit(0);
	}
	else
	{
		//fprintf(gpFile, "Initialization Sucessfull \n");
	}

	// Show Window
	ShowWindow(hwnd, iCmdShow);

	//Here instead of calling UpdateWindow(), call below 2 new functions
	SetForegroundWindow(hwnd);
	SetFocus(hwnd);

	// Game loop
	while (bDone == false)
	{
		if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
			{
				bDone = true;
			}
			else
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}
		}
		else
		{
			//Game Loop - Here the rendering happens
			if (gbActiveWindow == true)
			{
				// Here call update()

			}
			// render function
			display();
		}
	}

	uninitialize();

	return((int)msg.wParam);
}


// Converted D3D function D3DXVec4Transform
// Ref. - https://doxygen.reactos.org/de/d57/dll_2directx_2wine_2d3dx9__36_2math_8c.html#aad6fb24b9c4e362a8c547a72918e235b
// D3DXVec4Transform - Transforms a 4D vector by a given matrix.
glm::vec4 TransformCoord(glm::vec4 pv, glm::mat4 pm)
{
    glm::vec4 out;
    //x
   out[0] =  (pm[0][0] * pv[0] + 
              pm[1][0] * pv[1] + 
              pm[2][0] * pv[2] + 
              pm[3][0] * pv[3]);
    // y
    out[1] = (pm[0][1] * pv[0] + 
              pm[1][1] * pv[1] + 
              pm[2][1] * pv[2] + 
              pm[3][1] * pv[3]);
    // z          
    out[2] = (pm[0][2] * pv[0] + 
              pm[1][2] * pv[1] + 
              pm[2][2] * pv[2] + 
              pm[3][2] * pv[3]);

    // w          
    out[3] = (pm[0][3] * pv[0] + 
              pm[1][3] * pv[1] + 
              pm[2][3] * pv[2] + 
              pm[3][3] * pv[3]);
              
    return out;
}

// Ref. - Java OpenGL Math Library (JOML)
glm::mat4 invert(glm::mat4 v)
{
    // code
    glm::mat4 m = v;

    float a = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    float b = m[0][0] * m[1][2] - m[0][2] * m[1][0];
    float c = m[0][0] * m[1][3] - m[0][3] * m[1][0];
    float d = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    float e = m[0][1] * m[1][3] - m[0][3] * m[1][1];
    float f = m[0][2] * m[1][3] - m[0][3] * m[1][2];
    float g = m[2][0] * m[3][1] - m[2][1] * m[3][0];
    float h = m[2][0] * m[3][2] - m[2][2] * m[3][0];
    float i = m[2][0] * m[3][3] - m[2][3] * m[3][0];
    float j = m[2][1] * m[3][2] - m[2][2] * m[3][1];
    float k = m[2][1] * m[3][3] - m[2][3] * m[3][1];
    float l = m[2][2] * m[3][3] - m[2][3] * m[3][2];
    
    float det = a * l - b * k + c * j + d * i - e * h + f * g;
    
    float nm00, nm01, nm02, nm03, nm10, nm11, nm12, nm13, nm20, nm21, nm22, nm23, nm30, nm31, nm32, nm33;
    det = 1.0f / det;
    if (det == 0.0f) // addition from D3DXMatrixInverse 
        return glm::mat4(1.0);
    
    nm00 = ( m[1][1] * l - m[1][2] * k + m[1][3] * j) * det;
    nm01 = (-m[0][1] * l + m[0][2] * k - m[0][3] * j) * det;
    nm02 = ( m[3][1] * f - m[3][2] * e + m[3][3] * d) * det;
    nm03 = (-m[2][1] * f + m[2][2] * e - m[2][3] * d) * det;
    nm10 = (-m[1][0] * l + m[1][2] * i - m[1][3] * h) * det;
    nm11 = ( m[0][0] * l - m[0][2] * i + m[0][3] * h) * det;
    nm12 = (-m[3][0] * f + m[3][2] * c - m[3][3] * b) * det;
    nm13 = ( m[2][0] * f - m[2][2] * c + m[2][3] * b) * det;
    nm20 = ( m[1][0] * k - m[1][1] * i + m[1][3] * g) * det;
    nm21 = (-m[0][0] * k + m[0][1] * i - m[0][3] * g) * det;
    nm22 = ( m[3][0] * e - m[3][1] * c + m[3][3] * a) * det;
    nm23 = (-m[2][0] * e + m[2][1] * c - m[2][3] * a) * det;
    nm30 = (-m[1][0] * j + m[1][1] * h - m[1][2] * g) * det;
    nm31 = ( m[0][0] * j - m[0][1] * h + m[0][2] * g) * det;
    nm32 = (-m[3][0] * d + m[3][1] * b - m[3][2] * a) * det;
    nm33 = ( m[2][0] * d - m[2][1] * b + m[2][2] * a) * det;
    
    m[0][0] = nm00;
    m[0][1] = nm01;
    m[0][2] = nm02;
    m[0][3] = nm03;
    m[1][0] = nm10;
    m[1][1] = nm11;
    m[1][2] = nm12;
    m[1][3] = nm13;
    m[2][0] = nm20;
    m[2][1] = nm21;
    m[2][2] = nm22;
    m[2][3] = nm23;
    m[3][0] = nm30;
    m[3][1] = nm31;
    m[3][2] = nm32;
    m[3][3] = nm33;

    return m;
}

// unproject - to get 3D world space coordinates
glm::vec4 unproject(GLfloat winX, GLfloat winY, GLfloat winZ, glm::mat4 projectionMatrix, glm::mat4 viewMatrix, GLint viewport[4])
{
    glm::mat4 inverse;
	glm::vec4 in, out;

    // invet projection matrix
	inverse = invert(projectionMatrix * viewMatrix);
	//printMatrix(projectionMatrix, inverse);
		
	in[0]   =  winX;
    in[1]   =  WindowHeight-winY;
	in[2]   =  winZ;
    in[3]   =  1.0;
		
	// Map x and y from window coordinates
   	in[0]   = (in[0] - viewport[0]) / viewport[2];
    in[1]   = (in[1] - viewport[1]) / viewport[3];

	// Map to range -1 to 1 
    in[0]   = in[0] * 2 - 1;
    in[1]   = in[1] * 2 - 1;
    in[2]   = in[2] * 2 - 1;
		
	//transpose(inverse);
	out     = TransformCoord(in, inverse);
		
	out[0] /= out[3];
    out[1] /= out[3];
    out[2] /= out[3];
		

	/*fprintf(gpFile, "\n");
    
	fprintf(gpFile, "X %f\n", out[0]);
	fprintf(gpFile, "Y %f\n", out[1]);
	fprintf(gpFile, "Z %f\n", out[2]);*/

    return out;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
	//Function declarations
	void ToggleFullscreen(void);
	void resize(int, int);
	void uninitialize(void);



	getPointLight(mCurrentPointLightIndex, &tPoint);
	getSceneLight(mCurrentSceneLightIndex, &tScene);

	// code
	switch (iMsg)
	{
	case WM_SETFOCUS:
		gbActiveWindow = true;
		break;

	case WM_KILLFOCUS:
		gbActiveWindow = false;
		break;

	case WM_SIZE:
		WindowWidth 	= LOWORD(lParam);
		WindowHeight 	= HIWORD(lParam);
		resize(LOWORD(lParam), HIWORD(lParam));
		break;

	case WM_ERASEBKGND:
		return (0);

	case WM_CLOSE:
		DestroyWindow(hwnd);
		break;

	case WM_LBUTTONDOWN:

		/*static GLfloat xPos;
		static GLfloat yPos;
		static GLfloat zPos;
		int viewport[4];

		glm::vec4 temp;
		
		xPos = GET_X_LPARAM(lParam);	// get screen X position
		yPos = GET_Y_LPARAM(lParam);	// get screen Y position

		glReadPixels(xPos, WindowHeight-yPos, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &zPos);

		viewport[0] = 0; 			// viewpot's x
		viewport[1] = 0; 			// viewpot's y
		viewport[2] = WindowWidth;
		viewport[3] = WindowHeight;

		temp = unproject(xPos, yPos, zPos,  mCamera->getProjectionMatrixV2(), mCamera->getViewMatrix(), viewport);
		
		// debug
		//fprintf(gpFile, "Lbutton Down - X - %f\n", temp.x);
		//fprintf(gpFile, "Lbutton Down - Y - %f\n", temp.y);
		//fprintf(gpFile, "Lbutton Down - Z - %f\n", temp.z);*/
		//fflush(gpFile);

		/*if (mCurrentLightType == POINT_LIGHT)
		{
			tPoint.position.x = temp.x;
			tPoint.position.y = temp.y;
			//tPoint.position.z = temp.z;

			updatePointLight(&tPoint, mCurrentPointLightIndex);
						
			prepareSpotMap(POINT_LIGHT);

			TimerQueryBeginQuery(GBUFFER_QUERY);
			prepareGBuffer(WindowWidth, WindowHeight);
			TimerQueryEndQuery(GBUFFER_QUERY);

			TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
			prepareIndirectLight_original();
			TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
		}*/

		break;

	case WM_KEYDOWN:
		switch (LOWORD(wParam))
		{
			case VK_ESCAPE:
				DestroyWindow(hwnd);
				break;

			case VK_OEM_PLUS:

				if (mCurrentLightType == POINT_LIGHT)
				{
					mCurrentPointLightIndex++;
					if (mCurrentPointLightIndex >= getNumPointLights())
						mCurrentPointLightIndex = 0;
				}

				if (mCurrentLightType == SCENE_LIGHT)
				{
					mCurrentSceneLightIndex++;
					if (mCurrentSceneLightIndex >= getNumSceneLights())
						mCurrentSceneLightIndex = 0;
				}

				// debug
				//fprintf(gpFile, "Current Spot Light Index - %d\n", mCurrentSceneLightIndex);
				//fflush(gpFile);

				break;
			
			case 0x30: // 0
				
				if (zeroKeyIsPressed == 0)
				{
					setBufferSize(QUARTER, WindowWidth, WindowHeight);
					zeroKeyIsPressed = 1;
				}
				else if (zeroKeyIsPressed == 1)
				{
					setBufferSize(FULL, WindowWidth, WindowHeight);
					zeroKeyIsPressed = 0;
				}

				break;

			case 0x31: // 1
				
				if (mCurrentLightType == POINT_LIGHT)
					mCurrentLightType = SCENE_LIGHT;
				else if (mCurrentLightType == SCENE_LIGHT)
					mCurrentLightType = POINT_LIGHT;

				break;

			case 0x46:
				ToggleFullscreen();
				break;

			case VK_UP:
					// for atlas
					mIndex++;
					if (mIndex >= MAX_OBJECTS)
					mIndex = 0;

					// for spot map
					if (b == POSITION)
					b = NORMAL;
					else if (b == NORMAL)
					b = MATERIAL;
					else if (b == MATERIAL)
					b = DIRECTLIGHT;
					else if (b == DIRECTLIGHT)
					b = POSITION;
					// for mipmap
					level++;
					if (level > 7)
					level  = 0;
					// for tone mapping
					if (toneMap == 0)
					toneMap = 1;
					else if (toneMap == 1)
					toneMap = 0;
				break;

			case VK_DOWN:
					// for mipmaps
					level--;
					if (level < 0)
					level  = 7;
				break;

			case VK_SPACE:
				// debug
				fprintf(gpFile, "Point Light Pos - X - %f\n", tPoint.position.x);
				fprintf(gpFile, "Point Light Pos - Y - %f\n", tPoint.position.y);
				fprintf(gpFile, "Point Light Pos - Z - %f\n", tPoint.position.z);

				break;

			case 0x41: // a A

				mChangePosition = 0;
				mChangeAngle	= 1;
				mChangeLightColor = 0;
				mOrbitTheLight = 0;

				break;

			case 0x42:	// b B

				mNumRaysCount 	= 0;
				mRadiusCount 	= 0;
				mNumStepsCount 	= 0;
				mEnvMapBrightnessCount = 1;
				mSpreadCount = 0;

				break;

			case 0x43: //c C
				
				mChangePosition = 0;
				mChangeAngle	= 0;
				mChangeLightColor = 0;
				mOrbitTheLight = 1;

				break;

			case 0x44:	// d D
				
				mNumRaysCount 	= 0;
				mRadiusCount 	= 1;
				mNumStepsCount 	= 0;
				mEnvMapBrightnessCount = 0;
				mSpreadCount = 0;

				break;


			case 0x47: // g G
				
				if (mCurrentLightType == POINT_LIGHT)
				{
					if (mCurrentPointLightIndex == mNumPointLights-1)
					{
						addPointLight();

						PointLightData nPoint;
						nPoint.constantAttenuation    = 1.0f;
						nPoint.linearAttenuation	  = 0.7f;
						nPoint.quadraticAttenuation   = 2.8f;
						nPoint.angleX                 = 0.0f;
						nPoint.angleY                 = 0.0f;
						nPoint.angleZ                 = 0.0f;

						//Position
						nPoint.position.x             = 0.0f;
						nPoint.position.y             = 0.0f;
						nPoint.position.z             = 5.0f;

						// I
						nPoint.I.x                    = 500.0f;
						nPoint.I.y                    = 650.0f;
						nPoint.I.z                    = 750.0f;
						
						nPoint.radius				  = 50.0f;

						mCurrentPointLightIndex++;

						preparePointLight(&nPoint, mCurrentPointLightIndex);
						
						mNumPointLights++;
		
						prepareSpotMap(POINT_LIGHT);
						prepareGBuffer(WindowWidth, WindowHeight);
						if (mode == ORIGINAL)
						prepareIndirectLight_original();
						else if(mode == TEXARRAY)
						prepareIndirectLight_texarray();
						else if(mode == COMPUTE)
						prepareIndirectLight_compute();
					}
				}
				
				if (mCurrentLightType == SCENE_LIGHT)
				{
					if (mCurrentSceneLightIndex == mNumSceneLights-1)
					{
						addSpotLight();

						SceneLightData nScene;

						nScene.constantAttenuation    = 0.0f;
						nScene.quadraticAttenuation   = 1.0f;
						nScene.angleX                 = 0.0f;
						nScene.angleY                 = 0.0f;
						nScene.angleZ                 = 0.0f;
						nScene.cutoffAngle            = 20.0f;
						nScene.spotExponent           = 1.0f;

						//Position
						nScene.position.x             = 0.0f;
						nScene.position.y             = 0.0f;
						nScene.position.z             = 5.0f;

						// I
						nScene.I.x                    = 950.0f;
						nScene.I.y                    = 900.0f;
						nScene.I.z                    = 400.0f;
						
						nScene.spotDirection			 = glm::vec3(0.0f, 0.0f, -1.0f);

						mCurrentSceneLightIndex++;

						prepareSceneLight(&nScene, mCurrentSceneLightIndex);
						
						mNumSceneLights++;
						
						// debug
						//fprintf(gpFile, "Key Press G - Current Spot Light Index - %d\n", mCurrentSceneLightIndex);
						//fprintf(gpFile, "Key Press G - Total Spot Lights 		- %d\n", mNumSceneLights);
						//fflush(gpFile);

						prepareSpotMap(SCENE_LIGHT);
						prepareGBuffer(WindowWidth, WindowHeight);
						if (mode == ORIGINAL)
						prepareIndirectLight_original();
						else if(mode == TEXARRAY)
						prepareIndirectLight_texarray();
						else if(mode == COMPUTE)
						prepareIndirectLight_compute();
					}
				}

				break;

			case 0x48: // h H
				
				if (mCurrentLightType == POINT_LIGHT)
				{
					deletePointLight(mCurrentPointLightIndex);
					mCurrentPointLightIndex--;
					mNumPointLights--;

					prepareSpotMap(POINT_LIGHT);

					prepareGBuffer(WindowWidth, WindowHeight);
						if (mode == ORIGINAL)
						prepareIndirectLight_original();
						else if(mode == TEXARRAY)
						prepareIndirectLight_texarray();
						else if(mode == COMPUTE)
						prepareIndirectLight_compute();
				}

				if (mCurrentLightType == SCENE_LIGHT)
				{
					deleteSpotLight(mCurrentSceneLightIndex);
					mCurrentSceneLightIndex--;
					mNumSceneLights--;

					prepareSpotMap(SCENE_LIGHT);

					prepareGBuffer(WindowWidth, WindowHeight);
						if (mode == ORIGINAL)
						prepareIndirectLight_original();
						else if(mode == TEXARRAY)
						prepareIndirectLight_texarray();
						else if(mode == COMPUTE)
						prepareIndirectLight_compute();				
				}

				break;

			case 0x50: // p P

				mChangePosition = 1;
				mChangeAngle    = 0;
				mChangeLightColor = 0;
				mOrbitTheLight = 0;

				break;

			
			case 0x52:	// r R

				mNumRaysCount 	= 1;
				mRadiusCount 	= 0;
				mNumStepsCount 	= 0;
				mEnvMapBrightnessCount = 0;
				mSpreadCount = 0;

				break;

			case 0X53: // s S
				
				mNumRaysCount 	= 0;
				mRadiusCount 	= 0;
				mNumStepsCount 	= 1;
				mEnvMapBrightnessCount = 0;
				mSpreadCount = 0;

				break;

			case 0x54: // t T
				
				mNumRaysCount 	= 0;
				mRadiusCount 	= 0;
				mNumStepsCount 	= 0;
				mEnvMapBrightnessCount = 0;
				mSpreadCount = 1;

				break;

			case 0x58: // x X
				
				mXKeyPressed = 1;
				mYKeyPressed = 0;
				mZKeyPressed = 0;

				break;

			case 0x59: // y Y
				
				mXKeyPressed = 0;
				mYKeyPressed = 1;
				mZKeyPressed = 0;

				break;

			case 0x5A: // z Z
				
				mXKeyPressed = 0;
				mYKeyPressed = 0;
				mZKeyPressed = 1;

				break;

			case 0x4C: // l L
				
				mChangePosition = 0;
				mChangeAngle    = 0;
				mChangeLightColor = 1;
				mOrbitTheLight = 0;

				break;

			case VK_ADD:
				
				if (mode == ORIGINAL)
				{
					if (mNumRaysCount)
					{
						if (mNumRays_original < MAX_RAYS) mNumRays_original += 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_original += 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_original += 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_original += 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_original += 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
				}
				
				if (mode == TEXARRAY)
				{
					if (mNumRaysCount)
					{
						if (mNumRays_texarray < MAX_RAYS) mNumRays_texarray += 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_texarray += 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_texarray += 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_texarray += 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_texarray += 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
				}

				if (mode == COMPUTE)
				{
					if (mNumRaysCount)
					{
						if (mNumRays_compute < MAX_RAYS) mNumRays_compute += 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_compute += 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_compute += 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_compute += 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_compute += 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
				}

				break;

			case VK_SUBTRACT:
				
				if (mode == ORIGINAL)
				{		
					if (mNumRaysCount)
					{
						if (mNumRays_original > 3) mNumRays_original -= 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_original -= 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_original -= 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_original -= 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_original -= 1;
						resizeIndirectLight_original(WindowWidth, WindowHeight);
					}
				}

				if (mode == TEXARRAY)
				{		
					if (mNumRaysCount)
					{
						if (mNumRays_texarray > 3) mNumRays_texarray -= 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_texarray -= 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_texarray -= 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_texarray -= 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_texarray -= 1;
						resizeIndirectLight_texarray(WindowWidth, WindowHeight);
					}
				}

				if (mode == COMPUTE)
				{		
					if (mNumRaysCount)
					{
						if (mNumRays_compute > 3) mNumRays_compute -= 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mRadiusCount)
					{
						mRadius_compute -= 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mNumStepsCount)
					{
						mNumSteps_compute -= 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mEnvMapBrightnessCount)
					{
						mEnvMapBrightness_compute -= 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
					else if (mSpreadCount)
					{
						mSpread_compute -= 1;
						resizeIndirectLight_compute(WindowWidth, WindowHeight);
					}
				}

				break;

			default:
				break;
		}
		break;
	
	case WM_MOUSEWHEEL:
		
		break;

	case WM_DESTROY:
		//uninitialize();
		PostQuitMessage(0);
		break;

	default:
		break;
	}

	// send event message to AntTweakBar
	if(TwEventWin(hwnd, iMsg, wParam, lParam))
		return 0; 
		
	return (DefWindowProc(hwnd, iMsg, wParam, lParam));
}

void ToggleFullscreen(void)
{
	//code
	MONITORINFO mi;

	if (gbFullscreen == false)
	{
		dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

		if (dwStyle & WS_OVERLAPPEDWINDOW)
		{
			mi = { sizeof(MONITORINFO) };
			if (GetWindowPlacement(ghwnd, &wpPrev)
				&& GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
			{
				SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);

				SetWindowPos(ghwnd,
					HWND_TOP,
					mi.rcMonitor.left,
					mi.rcMonitor.top,
					mi.rcMonitor.right - mi.rcMonitor.left,
					mi.rcMonitor.bottom - mi.rcMonitor.top,
					SWP_NOZORDER | SWP_FRAMECHANGED);
			}

		}

		//ShowCursor(FALSE);
		gbFullscreen = true;
	}
	else
	{
		SetWindowLong(ghwnd,
			GWL_STYLE,
			dwStyle | WS_OVERLAPPEDWINDOW);

		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowPos(ghwnd,
			HWND_TOP,
			0,
			0,
			0,
			0,
			SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER);

		ShowCursor(TRUE);
		gbFullscreen = false;
	}
}

POINT prevMousePos;

int initialize(void)
{
	//function declarations
	void resize(int, int);
	void uninitialize(void);

	// variable declarations
	static PIXELFORMATDESCRIPTOR pfd;
	int iPixelFormatIndex;

	// code
	// Initialize pfd structure
	ZeroMemory(&pfd, sizeof(PIXELFORMATDESCRIPTOR));
	pfd.nSize 		= sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion 	= 1;
	pfd.dwFlags 	= PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	pfd.iPixelType 	= PFD_TYPE_RGBA;
	pfd.cColorBits 	= 32;
	pfd.cRedBits 	= 8;
	pfd.cGreenBits 	= 8;
	pfd.cBlueBits 	= 8;
	pfd.cAlphaBits 	= 8;
	pfd.cDepthBits 	= 24;

	ghdc = GetDC(ghwnd);

	iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
	//return index is always 1 based means it zero get return is failure
	if (iPixelFormatIndex == 0)
	{
		return (-1);
	}

	if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
	{
		return (-2);
	}

	ghrc = wglCreateContext(ghdc);
	if (ghrc == NULL)
	{
		return(-3);
	}
	if (wglMakeCurrent(ghdc, ghrc) == FALSE)
	{
		return(-4);
	}

	//GLEW intialization code for GLSL
	// IMPORTANT : it must be here.means after creating OpenGL Context
	// before using any opengl function
	result = glewInit();
	if (result != GLEW_OK)
	{
		fprintf(gpFile, "glewInit error.Exiting now\n");
		uninitialize();
	}

	

	PerspectiveProjectionMatrix = mat4::identity();

	
	// intialize the values
	rAngle = 0.0f;
	
	b = DIRECTLIGHT;

	level = 0; // current mipmap level

	toneMap = 1;

	mNumRaysCount = 0;

	mXKeyPressed = 0;
	mYKeyPressed = 0;
	mZKeyPressed = 0;
	
	mChangePosition = 0;
	mChangeAngle    = 0;
	mChangeLightColor	= 0;
	mOrbitTheLight  = 0;

	WindowWidth  = WIN_WIDTH;
	WindowHeight = WIN_HEIGHT;


	

	// calling following after getting value for perspective projection

	// ANT TWEAK BAR
	if (PrepareAntTweakBar() < 0)
	{
		fprintf(gpFile, "Preparing Ant Tweak Bar Failed.Exiting Now...\n");
		return -1;	
	}

	// TIME MANAGER
	TimeManagerInit();

	// TIME QUERIS
	PrepareTimerQueries();

	// OBJECT LOADING

	// debug
	//fprintf(gpFile, "\n");
	
	// Load Obj Model And Prepare To Draw
	if (LoadObjModels(MAX_OBJECTS, models, paths) < 0)
	{
		fprintf(gpFile, "obj Models or Related Files Did Not Get Loaded Successfully.Exiting Now...\n");
		return -1;
	}
	else
	{
		// debug
		//fprintf(gpFile, "\n");
		//fprintf(gpFile, "obj Models Loaded Successfully.\n");
		//fprintf(gpFile, "Total Triangle Count - %d\n", TotalTriangles);
	}
	
	// FONT
	if (!LoadFont("./media/fonts/arial.font"))
	{
		// debug
		fprintf(gpFile, "Loading the Font Failed.Exiting Now...\n");
		return -1;
	}

	// PREPARE CAMERA
    // Camera Data
    cameraData.fovh                 = 50.0f;
    cameraData.aspect               = (float)WindowWidth / (float)WindowHeight;
    cameraData.zNear                = 0.1f;
    cameraData.zFar                 = 1000.0f;
    cameraData.currentPoseIndex     = 0.0f; // default

    // Pose
    Pose pose;

    // Get Eye
    pose.userPosition.x             = 0.0f;
    pose.userPosition.y             = 0.0f;
    pose.userPosition.z             = 20.0f;

    // Get view Direction
    pose.angleX                     = 0.0f;
    pose.angleY                     = 0.0f;
    pose.angleZ                     = 0.0f;
    pose.viewDirection.x            = 0.0f;
    pose.viewDirection.y            = 0.0f;
    pose.viewDirection.z            = -1.0f;

    // Get Up Vector
    pose.upVector.x                 = 0.0f;
    pose.upVector.y                 = 1.0f;
    pose.upVector.z                 = 0.0f;

    cameraData.poses.push_back(pose);

    /// Camera

    mCamera = new Camera();
    mCamera->setPerspectiveFrustum(cameraData.fovh, cameraData.aspect/*float(mWindowWidth)/mWindowHeight*/, cameraData.zNear, cameraData.zFar);
    mCameraPoses = cameraData.poses;
        
    // set camera to "current" pose
    mCurrentCameraPoseIndex = cameraData.currentPoseIndex;

    mCamera->setUserPosition(mCameraPoses.at(mCurrentCameraPoseIndex).userPosition);
    mCamera->setAngleX(mCameraPoses.at(mCurrentCameraPoseIndex).angleX);
    mCamera->setAngleY(mCameraPoses.at(mCurrentCameraPoseIndex).angleY);
    mCamera->setAngleZ(mCameraPoses.at(mCurrentCameraPoseIndex).angleZ);


	// DISPLAY QUAD
	if (PrepareQuadPipeline() < 0)
	{
		//debug
		fprintf(gpFile, "Creating Quad Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}

	// TEXTURE ATLAS
	if (PrepareAtlasPipeline() < 0)
	{
		//debug
		fprintf(gpFile, "Creating Texture Atlas Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}
	prepareAtlas();

	// DISPLAY PIXELS
	if (PreparePixelPipeline() < 0)
	{
		//debug
		fprintf(gpFile, "Creating Pixel Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}

	// VOXELIZATION
	if (PrepareVoxelizationPipeline() < 0) // need to check loader shader call when no file is there
	{
		// debug
		fprintf(gpFile, "Creating Voxelelization Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}
	TimerQueryBeginQuery(VOXEL_QUERY);
	prepareVoxels();
	TimerQueryEndQuery(VOXEL_QUERY);

	
	// VOXEL VISUALIZATION
	if (PrepareVoxelVisualizationPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Voxel Visualization Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}
	

	// TILE-MAP
	
   	TileMapInit(POINT_SHADOWMAP_RESOLUTION, MAX_TILE_RES, NUM_QUAD_TREE_LEVELS);


	// POINT LIGHT

	for (int i = 0; i < NUM_DEFAULT_LIGHTS; i++)
	{
		PointLightData lPoint;
	
		lPoint.constantAttenuation    = 0.0f;
		lPoint.linearAttenuation	  = 0.7f;
		lPoint.quadraticAttenuation   = 5.8f;
		lPoint.angleX                 = 0.0f;
		lPoint.angleY                 = 0.0f;
		lPoint.angleZ                 = 0.0f;

		//Position
		lPoint.position.x             = 0.0f;
		lPoint.position.y             = 0.0f;
		lPoint.position.z             = 5.0f;

		// I
		lPoint.I.x                    = 500.0f;
		lPoint.I.y                    = 500.0f;
		lPoint.I.z                    = 500.0f;
		
		lPoint.radius				  = 50.0f;
		
		preparePointLight(&lPoint, i);

		mNumPointLights++;
	}

	// SPOT LIGHT

	for (int i = 0; i < NUM_DEFAULT_LIGHTS; i++)
	{
		SceneLightData lSpot;
	
		lSpot.constantAttenuation    = 0.0f;
		lSpot.quadraticAttenuation   = 1.0f;
		lSpot.angleX                 = 0.0f;
		lSpot.angleY                 = 0.0f;
		lSpot.angleZ                 = 0.0f;
		lSpot.cutoffAngle            = 40.0f;
		lSpot.spotExponent           = 1.0f;

		//Position
		lSpot.position.x             = 0.0f;
		lSpot.position.y             = 0.0f;
		lSpot.position.z             = 5.0f;

		// I
		lSpot.I.x                    = 950.0f;
		lSpot.I.y                    = 900.0f;
		lSpot.I.z                    = 400.0f;
		
		lSpot.spotDirection			 = glm::vec3(0.0f, 0.0f, -1.0f);

		prepareSceneLight(&lSpot, i);

		mNumSceneLights++;
	}

	// REFLECTIVE SHADOW MAPS
	if (PrepareSpotMapRendererPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Spot Map Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	prepareSpotMap(BOTH);
	

	// VIEW DEPTH
	if (PrepareDepthVisualizationPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Depth View Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	
	// MIP-MAP
	if (PrepareMipmapPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Mipmap Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	TimerQueryBeginQuery(MIP_MAP_QUERY);
	prepareMipmaps();
	TimerQueryEndQuery(MIP_MAP_QUERY);

	// ENVIRONMENT MAP
	if (PrepareEnvMap() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Environment Map Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}

	// GBUFFER
	if (PrepareGbufferPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating GBuffer Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}
	TimerQueryBeginQuery(GBUFFER_QUERY);
	prepareGBuffer();
	TimerQueryEndQuery(GBUFFER_QUERY);

	// TONE MAPPING
	if (PrepareToneMappingPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Creating GBuffer Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	

	// INDIRECT LIGHT - ORIGINAL
	if (PrepareIndirectLightPipeline_original() < 0)
	{
		fprintf(gpFile, "Creating Indirect Light - Original Pipeline Failed. Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	// TimerQuery
	prepareIndirectLight_original();


	// INDIRECT LIGHT - COMPUTE
	if (PrepareIndirectLightPipeline_compute() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Indirect Light - Compute Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	// TimerQuery
	prepareIndirectLight_compute();
	

	// INDIRECT LIGHT - TEXARRAY
	if (PrepareIndirectLightPipeline_texarray() < 0)
	{
		fprintf(gpFile, "Creating Indirect Light - texarray Pipeline Failed. Exiting Now...\n");
		uninitialize();
		exit(0);
	}
	// Time Query
	prepareIndirectLight_texarray();


	// SHADER POOL
	if (PrepareShaderPoolPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Preparing Shader Pool Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}

	// FILTER
	if (PrepareFilterPipeline() < 0)
	{
		// debug
		fprintf(gpFile, "Preparing Filter Pipeline Failed.Exiting Now...\n");
		uninitialize();
		exit(0);	
	}

	// SAMPLER
	PrepareSamplers();


	// CONE
	makeCone(CONE_RADIUS, CONE_SLICES, CONE_STACKS, CONE_HEIGHT);


	// COUNT
	CalculateTotalCodeLinesCount();



	mStockTexture 			= createWhitePixelTexture();
	
	mCurrentPointLightIndex = getNumPointLights()-1;
	
	mCurrentSceneLightIndex = getNumSceneLights() -1;

	zeroKeyIsPressed   		= 0;
	
	mCurrentLightType  		= SCENE_LIGHT;

	
	POINT pos;
	GetCursorPos(&pos);
    MapWindowPoints(NULL, ghwnd, &pos, 1);

	prevMousePos = pos;

	// debug
	//fprintf(gpFile, "Current Light Index %d\n", mCurrentPointLightIndex);

		//warm up call to resize
	resize(WindowWidth, WindowHeight);
	
	return 0;
}

void resize(int width, int height)
{
	// code
	if (height == 0)
	{
		height = 1;
	}

	// debug
	//fprintf(gpFile, "Width  - %d\n", width);
	//fprintf(gpFile, "Height - %d\n", height);

	glViewport(0, 0, (GLsizei)width, (GLsizei)height);

	PerspectiveProjectionMatrix = perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 2000.0f);

	// resize textures and fbos

	if (isGBufferFilled())
	{
		// reisze gbuffer
		resizeGBuffer(width, height);

		// reisze tone map
		resizeToneMap(width, height);
		

			// resize indirect light
			if ((mode == ORIGINAL) && isIndirectLightBufferFilled_original())
			{
				resizeIndirectLight_original(width, height);
				resizeFilter(width, height);
			}
			else if ((mode == TEXARRAY) && isIndirectLightBufferFilled_texarray())
			{
				resizeIndirectLight_texarray(width, height);
				resizeFilter(width, height);
			}
			else if ((mode == COMPUTE) && isIndirectLightBufferFilled_compute())
			{
				resizeIndirectLight_compute(width, height);
				resizeFilter(width, height);
			}
	}

	if (IsAntTweakBarInitialized())
	{
		ResizeAntTweakBar(width, height);
	}
}

void displayVoxels(void)
{
	glUseProgram(0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glClearColor(1, 1, 1, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	// unbind all textures
    for(int i = 0; i < 8; i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_1D, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

	glEnable(GL_DEPTH_TEST);

	drawVoxelsAsCubesInstanced();

	glUseProgram(0);

	glDisable(GL_DEPTH_TEST);
}


void displayVoxelsMipmapped(void)
{
	glUseProgram(0);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glClearColor(1, 1, 1, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// unbind all textures
    for(int i = 0; i < 8; i++)
    {
        glActiveTexture(GL_TEXTURE0 + i);
        glBindTexture(GL_TEXTURE_1D, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

	glEnable(GL_DEPTH_TEST);

	drawVoxelsAsCubesInstancedMipmapped(level);

	glUseProgram(0);

	glDisable(GL_DEPTH_TEST);
}

GLvoid displayEnvMap(GLvoid)
{
	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
	glUniform1i(textureSamplerUniform_screen_quad, 0);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
	
	glDepthMask(GL_TRUE);

	glBindTexture(GL_TEXTURE_2D, 0);

	glUseProgram(0);
}

GLvoid displayGBuffer(GLvoid)
{
	glViewport(WindowWidth-720, WindowHeight-350, WindowWidth/4, WindowHeight/4);

	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getBuffer(NORMAL, FULL)); //mGBuffer.at(FULL).at(b)
	glUniform1i(textureSamplerUniform_screen_quad, 0);

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
	
	glUseProgram(0);

	// reset

	glViewport(0, 0, WindowWidth, WindowHeight);
}

GLvoid displayToneMappedLight(GLvoid)
{
	glBindFramebuffer(GL_FRAMEBUFFER, fboTonemap);

	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(DIRECTLIGHT));
	glUniform1i(textureSamplerUniform_screen_quad, 0);

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glUseProgram(0);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glViewport(0, 0, WindowWidth, WindowHeight);
	
	
	// linera / log tone mapping
	
	glUseProgram(pToneMapSimple);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mInputTex);
	glUniform1i(samplerUniform_pToneMapSimple, 0);

	glUniform1f(maxRadianceUniform_pToneMapSimple, mSimpleMaxRadiance);
	glUniform1f(gammaExponentUniform_pToneMapSimple, 1.0f/mGammaExponent);
	glUniform1f(cUniform_pToneMapSimple, 1.0 / log2(1.0 + mSimpleMaxRadiance));

	glUniform1i(logToneMapUniform_pToneMapSimple, toneMap);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

   	glDepthMask(GL_TRUE);

	glUseProgram(0);


	// only gamma correction
	
	/*glUseProgram(pQuadGamma);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mInputTex);
	glUniform1i(samplerUniform_pQuadGamma, 0);

	glUniform1f(gammaExponentUniform_pQuadGamma, 1.0f/mGammaExponent);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

   	glDepthMask(GL_TRUE);*/

	glUseProgram(0);

}


GLvoid displayIndirectLight(GLvoid)
{
	GLuint resultTex = 0;
	GLuint bufferWidth, bufferHeight;

	if (mode == ORIGINAL)
	{
		resultTex 		= getIndirectLightResult_original();
		bufferWidth 	= getCurrentBufferWidth_original();
		bufferHeight 	= getCurrentBufferHeight_original();
	}
	else if (mode == TEXARRAY)
	{
		resultTex 		= getIndirectLightResult_texarray();
		bufferWidth 	= getCurrentBufferWidth_texarray();
		bufferHeight 	= getCurrentBufferHeight_texarray();
	}
	else if(mode == COMPUTE)
	{
		resultTex 		= getIndirectLightResult_compute();
		bufferWidth 	= getCurrentBufferWidth_compute();
		bufferHeight 	= getCurrentBufferHeight_compute();
	}
	
	GLuint inputTex = resultTex;

	upsampleSpatial(inputTex, bufferWidth, bufferHeight); // width height from indirect light
	
	resultTex = getResult();

	addSurfaceDetail(resultTex);

	resultTex = getResult();

	glBindFramebuffer(GL_FRAMEBUFFER, fboTonemap);

	// raw output

	/*glUseProgram(pWriteContrib);
	
	glUniform1f(contribUniform_pWriteContrib, 1.0f);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, resultTex);
	glUniform1i(samplerUniform_pWriteContrib, 0);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glDepthMask(GL_TRUE);
	
	glUseProgram(0);*/
	

	//direct + indirect light
	glUseProgram(pQuadCombine);

	// direct light
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getBuffer(DIRECTLIGHT, FULL));  //mGBuffer.at(FULL).at(DIRECTLIGHT)
	glUniform1i(directLightBufferUniform_pQuadCombine, 0);
	// indirect light
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, resultTex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glUniform1i(indirectLightBufferUniform_pQuadCombine, 1);
	// material
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, getBuffer(MATERIAL, FULL));	//mGBuffer.at(FULL).at(MATERIAL)
	glUniform1i(materialBufferUniform_pQuadCombine, 2);
	// position
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, getBuffer(POSITION, FULL));   //mGBuffer.at(FULL).at(POSITION)
	glUniform1i(positionBufferUniform_pQuadCombine, 3);
	
	
	glUniform1i(addDirectLightUniform_pQuadCombine, 1);
	glUniform1f(scaleLdirUniform_pQuadCombine, 1.0); 	//GLfloat mDirectLightScaleFactor = 1.0;
	glUniform1f(scaleILUniform_pQuadCombine, 1.0f);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glDepthMask(GL_TRUE);

	glUseProgram(0);



	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glViewport(0, 0, WindowWidth, WindowHeight);
	
	// linera / log tone mapping
	
	glUseProgram(pToneMapSimple);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getInputTex());
	glUniform1i(samplerUniform_pToneMapSimple, 0);

	glUniform1f(maxRadianceUniform_pToneMapSimple, mSimpleMaxRadiance);
	glUniform1f(gammaExponentUniform_pToneMapSimple, 1.0f/mGammaExponent);
	glUniform1f(cUniform_pToneMapSimple, 1.0 / log2(1.0 + mSimpleMaxRadiance));

	glUniform1i(logToneMapUniform_pToneMapSimple, toneMap);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

   	glDepthMask(GL_TRUE);

	glUseProgram(0);
	
	/*glUseProgram(pQuadGamma);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mInputTex);
	glUniform1i(samplerUniform_pQuadGamma, 0);

	glUniform1f(gammaExponentUniform_pQuadGamma, 1.0f/mGammaExponent);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

   	glDepthMask(GL_TRUE);*/
}

GLvoid displayAtlas(GLvoid)
{	
	// code

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, WindowWidth, WindowHeight);

	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getAtlasTexture(mIndex));	
	
	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glBindTexture(GL_TEXTURE_2D, 0);

	glUseProgram(0);
}

GLvoid displayAtlasWithPixels(GLvoid)
{
	// code

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, WindowWidth, WindowHeight);

	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getAtlasTexture(mIndex));

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glBindTexture(GL_TEXTURE_2D, 0);

	// render valid pixels
	glBindVertexArray(getModel(mIndex).vao_pixels);
	glDrawArrays(GL_POINTS, 0, getModel(mIndex).pNumPixels);
	glBindVertexArray(0);

	glUseProgram(0);

	
	glUseProgram(pPixels);

	mat4 modelMatrix 					= mat4::identity();
	mat4 viewMatrix						= mat4::identity();
	mat4 orthoGraphicProjectionMatrix 	= ortho(0, ATLAS_WIDTH, 0, ATLAS_HEIGHT, -10, 10);

	glUniformMatrix4fv(modelMatrixUniform_pPixels, 		1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform_pPixels,   	1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform_pPixels, 1, GL_FALSE, orthoGraphicProjectionMatrix);

	// render valid pixels
	glBindVertexArray(getModel(mIndex).vao_pixels);
	glDrawArrays(GL_POINTS, 0,getModel(mIndex).pNumPixels);
	glBindVertexArray(0);

	glUseProgram(0);
}

GLvoid drawSceneBBox(GLvoid)
{
	glUseProgram(pDefaultGeometry);

	glm::mat4 modelMatrix = glm::mat4(1.0);
	glm::mat4 viewMatrix  = glm::mat4(1.0);

	//viewMatrix		 			= mCamera->getViewMatrix() *  glm::rotate(modelMatrix, -300.0f, glm::vec3(0.0f, 1.0f, 0.0f));;
	viewMatrix		 			= mCamera->getViewMatrix();
	const GLfloat* projMatrix   = mCamera->getProjectionMatrix();
	
	glUniformMatrix4fv(modelMatrixUniform_pDefaultGeometry, 1, GL_FALSE, &modelMatrix[0][0]);
	glUniformMatrix4fv(viewMatrixUniform_pDefaultGeometry,  1, GL_FALSE, &viewMatrix[0][0]);
	glUniformMatrix4fv(projectionMatrixUniform_pDefaultGeometry, 1, GL_FALSE, projMatrix);

	glLineWidth(1.5);

	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	glBindVertexArray(vao_sbbox);
	
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 4, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 8, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 16, 4);
	glDrawArrays(GL_TRIANGLE_FAN, 20, 4);

	glBindVertexArray(0);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glUseProgram(0);
}

void drawAABBox(void)
{
	glUseProgram(pDefaultGeometry);

	glm::mat4 modelMatrix = glm::mat4(1.0);
	glm::mat4 viewMatrix  = glm::mat4(1.0);

	//viewMatrix		 			= mCamera->getViewMatrix() *  glm::rotate(modelMatrix, -260.0f, glm::vec3(0.0f, 1.0f, 0.0f));;

	viewMatrix		 			= mCamera->getViewMatrix();
	const GLfloat* projMatrix   = mCamera->getProjectionMatrix();
	


	glUniformMatrix4fv(modelMatrixUniform_pDefaultGeometry, 1, GL_FALSE, &modelMatrix[0][0]);
	glUniformMatrix4fv(viewMatrixUniform_pDefaultGeometry,  1, GL_FALSE, &viewMatrix[0][0]);
	glUniformMatrix4fv(projectionMatrixUniform_pDefaultGeometry, 1, GL_FALSE, projMatrix);

	glLineWidth(1.5);

	glEnable(GL_DEPTH_TEST);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		glBindVertexArray(models[i].vao_aabb);
	
		glDrawArrays(GL_TRIANGLE_FAN, 0,  4);
		glDrawArrays(GL_TRIANGLE_FAN, 4,  4);
		glDrawArrays(GL_TRIANGLE_FAN, 8,  4);
		glDrawArrays(GL_TRIANGLE_FAN, 12, 4);
		glDrawArrays(GL_TRIANGLE_FAN, 16, 4);
		glDrawArrays(GL_TRIANGLE_FAN, 20, 4);

		glBindVertexArray(0);
	}

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glUseProgram(0);
}


GLvoid displaySpotMap(GLvoid)
{
	glViewport(WindowWidth-720, WindowHeight-650, WindowWidth/4, WindowHeight/4);
	glUseProgram(screen_quad);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getSpotMap(static_cast<SpotBuffer>(b), mCurrentSceneLightIndex)); // for spot light index 0
	glUniform1i(textureSamplerUniform_screen_quad, 0);
	
	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix  = mat4::identity();

	modelMatrix      = translate(0.0f, 0.0f, -1.8f);
	
	glUniformMatrix4fv(projectionMatrixUniform_quad, 1, GL_FALSE, PerspectiveProjectionMatrix);
	glUniformMatrix4fv(viewMatrixUniform_quad, 		 1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(modelMatrixUniform_quad,      1, GL_FALSE, modelMatrix);

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);

	glBindTexture(GL_TEXTURE_2D, 0);

	glUseProgram(0);


	// reset
	glViewport(0, 0, WindowWidth, WindowHeight);
}



void DisplayInfo(void)
{
	// code
	
	PrintFont(glm::vec2(-0.95f, 0.86f), 0.04f, Color(0.80f, 0.80f, 0.80f), "FPS: %.2f", GetFPS());
	
	if (showProfilingInfo)
	{	
		PrintFont(glm::vec2(0.42f,  0.84f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Frame Interval: %.2f", GetFrameInterval());

		// MODE - ORIGINAL
		if (mode == ORIGINAL)
		{
			PrintFont(glm::vec2(0.42f,  0.77f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect: %.4f", GetCpuElapsedTime(INDIRECT_LIGHT_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.70f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect: %.4f", GetGpuElapsedTime(INDIRECT_LIGHT_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.63f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - intersect: %.4f", GetCpuElapsedTime(INTERSECT_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - intersect: %.4f", GetGpuElapsedTime(INTERSECT_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - spot look up: %.4f", GetCpuElapsedTime(SPOT_LOOK_UP_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - spot look up: %.4f", GetGpuElapsedTime(SPOT_LOOK_UP_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - clamp to zero: %.4f", GetCpuElapsedTime(CLAMP_TO_ZERO_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - clamp to zero: %.4f", GetGpuElapsedTime(CLAMP_TO_ZERO_QUERY_ORIGINAL));
			PrintFont(glm::vec2(0.42f,  0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - gbuffer: %.4f", GetCpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - gbuffer: %.4f", GetGpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spotmap: %.4f", GetCpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f,  0.00f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spotmap: %.4f", GetGpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - voxel: %.4f", GetCpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - voxel: %.4f", GetGpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spot shadow map: %.4f", GetCpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spot shadow map: %.4f", GetGpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - point shadow map: %.4f", GetCpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - point shadow map: %.4f", GetGpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - mip map: %.4f", GetCpuElapsedTime(MIP_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - mip map: %.4f", GetGpuElapsedTime(MIP_MAP_QUERY));

			PrintFont(glm::vec2(0.42f, -0.76f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Number Of Rays: %d", mNumRays_original);
			PrintFont(glm::vec2(0.42f, -0.83f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Mode: %s", (mode==0) ? "Original" : (mode==1) ? "TexArray" : "Compute");
		}

		// MODE - COMPUTE
		if (mode == COMPUTE)
		{
			PrintFont(glm::vec2(0.42f,  0.77f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect: %.4f", GetCpuElapsedTime(INDIRECT_LIGHT_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.70f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect: %.4f", GetGpuElapsedTime(INDIRECT_LIGHT_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.63f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - intersect: %.4f", GetCpuElapsedTime(INTERSECT_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - intersect: %.4f", GetGpuElapsedTime(INTERSECT_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - spot look up: %.4f", GetCpuElapsedTime(SPOT_LOOK_UP_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - spot look up: %.4f", GetGpuElapsedTime(SPOT_LOOK_UP_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - clamp to zero: %.4f", GetCpuElapsedTime(CLAMP_TO_ZERO_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - clamp to zero: %.4f", GetGpuElapsedTime(CLAMP_TO_ZERO_QUERY_COMPUTE));
			PrintFont(glm::vec2(0.42f,  0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - gbuffer: %.4f", GetCpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - gbuffer: %.4f", GetGpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spotmap: %.4f", GetCpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f,  0.00f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spotmap: %.4f", GetGpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - voxel: %.4f", GetCpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - voxel: %.4f", GetGpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spot shadow map: %.4f", GetCpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spot shadow map: %.4f", GetGpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - point shadow map: %.4f", GetCpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - point shadow map: %.4f", GetGpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - mip map: %.4f", GetCpuElapsedTime(MIP_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - mip map: %.4f", GetGpuElapsedTime(MIP_MAP_QUERY));

			PrintFont(glm::vec2(0.42f, -0.76f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Number Of Rays: %d", mNumRays_compute);
			PrintFont(glm::vec2(0.42f, -0.83f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Mode: %s", (mode==0) ? "Original" : (mode==1) ? "TexArray" : "Compute");
		}

		// MODE - TEXARRAY
		if (mode == TEXARRAY)
		{
			PrintFont(glm::vec2(0.42f,  0.77f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect: %.4f", GetCpuElapsedTime(INDIRECT_LIGHT_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.70f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect: %.4f", GetGpuElapsedTime(INDIRECT_LIGHT_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.63f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - intersect: %.4f", GetCpuElapsedTime(INTERSECT_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - intersect: %.4f", GetGpuElapsedTime(INTERSECT_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - spot look up: %.4f", GetCpuElapsedTime(SPOT_LOOK_UP_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - spot look up: %.4f", GetGpuElapsedTime(SPOT_LOOK_UP_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - indirect - clamp to zero: %.4f", GetCpuElapsedTime(CLAMP_TO_ZERO_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - indirect - clamp to zero: %.4f", GetGpuElapsedTime(CLAMP_TO_ZERO_QUERY_TEXARRAY));
			PrintFont(glm::vec2(0.42f,  0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - gbuffer: %.4f", GetCpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - gbuffer: %.4f", GetGpuElapsedTime(GBUFFER_QUERY));
			PrintFont(glm::vec2(0.42f,  0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spotmap: %.4f", GetCpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f,  0.00f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spotmap: %.4f", GetGpuElapsedTime(SPOTMAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.07f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - voxel: %.4f", GetCpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.14f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - voxel: %.4f", GetGpuElapsedTime(VOXEL_QUERY));
			PrintFont(glm::vec2(0.42f, -0.21f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - spot shadow map: %.4f", GetCpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.28f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - spot shadow map: %.4f", GetGpuElapsedTime(SPOT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.35f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - point shadow map: %.4f", GetCpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.42f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - point shadow map: %.4f", GetGpuElapsedTime(POINT_SHADOW_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.49f), 0.015f, Color(0.80f, 0.80f, 0.80f), "CPU time - mip map: %.4f", GetCpuElapsedTime(MIP_MAP_QUERY));
			PrintFont(glm::vec2(0.42f, -0.56f), 0.015f, Color(0.80f, 0.80f, 0.80f), "GPU time - mip map: %.4f", GetGpuElapsedTime(MIP_MAP_QUERY));

			PrintFont(glm::vec2(0.42f, -0.76f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Number Of Rays: %d", mNumRays_texarray);
			PrintFont(glm::vec2(0.42f, -0.83f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Mode: %s", (mode==0) ? "Original" : (mode==1) ? "TexArray" : "Compute");
		}
	}

	if(showLineCount)
	{
		PrintFont(glm::vec2(0.42f, -0.76f), 0.015f, Color(0.80f, 0.80f, 0.80f), "Total Lines of Code: %d", GetTotalCodeLinesCount());
	}
}


float deltaTime = 0.0f;
float horizontalAngle = 3.14f;
float verticalAngle = 0.0f;
float mouseSpeed = 0.005f;
float speed = 3.0f; // 3 units / second

void display(void)
{
	//code

	POINT currentMousePos;
	GetCursorPos(&currentMousePos);
    MapWindowPoints(NULL, ghwnd, &currentMousePos, 1);

	// Compute new orientation
	horizontalAngle += mouseSpeed * float(WindowWidth/2  - currentMousePos.x );
	verticalAngle   += mouseSpeed * float(WindowHeight/2 - currentMousePos.y );

	// Direction : Spherical coordinates to Cartesian coordinates conversion
	glm::vec3 direction(
		cos(verticalAngle) * sin(horizontalAngle), 
		sin(verticalAngle),
		cos(verticalAngle) * cos(horizontalAngle)
	);

	// Right vector
	glm::vec3 right = glm::vec3(
		sin(horizontalAngle - 3.14f/2.0f), 
		0,
		cos(horizontalAngle - 3.14f/2.0f)
	);
	
	// Up vector
	glm::vec3 up = glm::cross( right, direction );

	glm::vec3 position = mCamera->getUserPosition();

	// Move forward
	if (::GetAsyncKeyState(VK_UP) & 0x8000f){
		position += direction * deltaTime * speed;
	}
	// Move backward
	if (::GetAsyncKeyState(VK_DOWN) & 0x8000f){
		position -= direction * deltaTime * speed;
	}
	// Strafe right
	if (::GetAsyncKeyState(VK_RIGHT) & 0x8000f){
		position += right * deltaTime * speed;
	}
	// Strafe left
	if (::GetAsyncKeyState(VK_LEFT) & 0x8000f){
		position -= right * deltaTime * speed;
	}

	mCamera->updateViewMatrix(position, 
							position+direction, 
							up);

	TimeManagerUpdate();
	
	if (::GetAsyncKeyState(VK_RIGHT) & 0x8000f)
	{
		if (mChangePosition == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				if (mXKeyPressed == 1)
				tPoint.position.x += 0.05f;
				else if (mYKeyPressed == 1)
				tPoint.position.y += 0.05f;
				else if (mZKeyPressed == 1)
				tPoint.position.z += 0.05f;

				updatePointLight(&tPoint, mCurrentPointLightIndex);

				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}

			if (mCurrentLightType == SCENE_LIGHT)
			{
				if (mXKeyPressed == 1)
				tScene.position.x += 0.05f;
				else if (mYKeyPressed == 1)
				tScene.position.y += 0.05f;
				else if (mZKeyPressed == 1)
				tScene.position.z += 0.05f;

				updateSceneLight(&tScene, mCurrentSceneLightIndex);

				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
		else if (mChangeAngle == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				// debug
				fprintf(gpFile, "Inside change angle point light.\n");

				if (mXKeyPressed == 1)
				tPoint.angleX	+= 0.05f;
				else if (mYKeyPressed == 1)
				tPoint.angleY 	+= 0.05f;
				else if (mZKeyPressed == 1)
				tPoint.angleZ 	+= 0.05f;
			
				updatePointLight(&tPoint, mCurrentPointLightIndex);
						
				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}

			if (mCurrentLightType == SCENE_LIGHT)
			{
				// debug
				fprintf(gpFile, "Inside change angle spot light.\n");

				if (mXKeyPressed == 1)
				tScene.angleX	+= 0.05f;
				else if (mYKeyPressed == 1)
				tScene.angleY 	+= 0.05f;
				else if (mZKeyPressed == 1)
				tScene.angleZ 	+= 0.05f;
				
				updateSceneLight(&tScene, mCurrentSceneLightIndex);

				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
		else if (mChangeLightColor == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				if (mXKeyPressed == 1)
				tPoint.I.x += 10.05f;
				else if (mYKeyPressed == 1)
				tPoint.I.y += 10.05f;
				else if (mZKeyPressed == 1)
				tPoint.I.z += 10.05f;

				updatePointLight(&tPoint, mCurrentPointLightIndex);

				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}

			if (mCurrentLightType == SCENE_LIGHT)
			{
				if (mXKeyPressed == 1)
				tScene.I.x += 10.05f;
				else if (mYKeyPressed == 1)
				tScene.I.y += 10.05f;
				else if (mZKeyPressed == 1)
				tScene.I.z += 10.05f;

				updateSceneLight(&tScene, mCurrentSceneLightIndex);

				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
		else if (mOrbitTheLight == 1)
		{
			if (mCurrentLightType == SCENE_LIGHT)
			{
				GLfloat xval = SPOT_RADIUS*cos(rAngle);
				GLfloat zval = SPOT_RADIUS*sin(rAngle);

				// debug
				//fprintf(gpFile, "z value - %f\n", zval);

				tScene.position 		= glm::vec3( xval, 	0.0f,  zval);
				tScene.spotDirection	= glm::vec3(-xval, 	0.0f, -zval);
				
				updateSceneLight(&tScene, mCurrentSceneLightIndex);
				
				rAngle += 0.05f;

				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
	}

	if (::GetAsyncKeyState(VK_LEFT) & 0x8000f)
	{
		if (mChangePosition == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				if (mXKeyPressed == 1)
				tPoint.position.x -= 0.05f;
				else if (mYKeyPressed == 1)
				tPoint.position.y -= 0.05f;
				else if (mZKeyPressed == 1)
				tPoint.position.z -= 0.05f;

				updatePointLight(&tPoint, mCurrentPointLightIndex);

				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
					
			if (mCurrentLightType == SCENE_LIGHT)
			{
				if (mXKeyPressed == 1)
				tScene.position.x -= 0.05f;
				else if (mYKeyPressed == 1)
				tScene.position.y -= 0.05f;
				else if (mZKeyPressed == 1)
				tScene.position.z -= 0.05f;

				updateSceneLight(&tScene, mCurrentSceneLightIndex);

				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
		else if (mChangeAngle == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				if (mXKeyPressed == 1)
				tPoint.angleX	-= 0.05f;
				else if (mYKeyPressed == 1)
				tPoint.angleY -= 0.05f;
				else if (mZKeyPressed == 1)
				tPoint.angleZ -= 0.05f;

				updatePointLight(&tPoint, mCurrentPointLightIndex);

				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
					
			if (mCurrentLightType == SCENE_LIGHT)
			{
				if (mXKeyPressed == 1)
				tScene.angleX -= 0.05f;
				else if (mYKeyPressed == 1)
				tScene.angleY -= 0.05f;
				else if (mZKeyPressed == 1)
				tScene.angleZ -= 0.05f;

				updateSceneLight(&tScene, mCurrentSceneLightIndex);
						
				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
		else if (mChangeLightColor == 1)
		{
			if (mCurrentLightType == POINT_LIGHT)
			{
				if (mXKeyPressed == 1)
				tPoint.I.x -= 10.05f;
				else if (mYKeyPressed == 1)
				tPoint.I.y -= 10.05f;
				else if (mZKeyPressed == 1)
				tPoint.I.z -= 10.05f;

				updatePointLight(&tPoint, mCurrentPointLightIndex);	

				prepareSpotMap(POINT_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}

			if (mCurrentLightType == SCENE_LIGHT)
			{
				if (mXKeyPressed == 1)
				tScene.I.x -= 10.05f;
				else if (mYKeyPressed == 1)
				tScene.I.y -= 10.05f;
				else if (mZKeyPressed == 1)
				tScene.I.z -= 10.05f;

				updateSceneLight(&tScene, mCurrentSceneLightIndex);
						
				prepareSpotMap(SCENE_LIGHT);

				TimerQueryBeginQuery(GBUFFER_QUERY);
				prepareGBuffer(WindowWidth, WindowHeight);
				TimerQueryEndQuery(GBUFFER_QUERY);

				if (mode == ORIGINAL)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
					prepareIndirectLight_original();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_ORIGINAL);
				}
				else if(mode == TEXARRAY)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
					prepareIndirectLight_texarray();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_TEXARRAY);
				}
				else if(mode == COMPUTE)
				{
					TimerQueryBeginQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
					prepareIndirectLight_compute();
					TimerQueryEndQuery(INDIRECT_LIGHT_QUERY_COMPUTE);
				}
			}
		}
	}

	AddQueryResult();

	//renderFullScreenQuad();
	// 
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glClearColor(0.10f, 0.10f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, WindowWidth, WindowHeight);
	//displayAtlas();
	//displayAtlasWithPixels();
	//displayVoxels();
	//displayVoxelsMipmapped();
	//displayEnvMap();
	//displayToneMappedLight();
	displayIndirectLight();
	
	//drawConeGeometry();

	if (showSceneAABB)
	drawSceneBBox();
	
	if (showAABB)
	drawAABBox();

	if (showGbuffer)
	displayGBuffer();
	
	if (showSpotMap)
	displaySpotMap();

	AddAntTweakSurface();
	

	DisplayInfo();

	UpdateFontBuffer();
	
	AddFontSurface();



	SwapBuffers(ghdc);

	deltaTime += 0.005f;
}

void uninitialize(void)
{
	//code

	//check whether fullscreen or not if it is, then restore to
	// normal size & then proceed for uninitialization
	if (gbFullscreen == true)
	{
		// code
		SetWindowLong(ghwnd,
			GWL_STYLE,
			dwStyle | WS_OVERLAPPEDWINDOW);

		SetWindowPlacement(ghwnd, &wpPrev);
		SetWindowPos(ghwnd,
			HWND_TOP,
			0,
			0,
			0,
			0,
			SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER);


		ShowCursor(TRUE);
	}

	//break the current context
	if (wglGetCurrentContext() == ghrc)
	{
		wglMakeCurrent(NULL, NULL);
	}

	if (ghrc)
	{
		wglDeleteContext(ghrc);
		ghrc = NULL;
	}

	if (ghdc)
	{
		ReleaseDC(ghwnd, ghdc);
		ghdc = NULL;
	}

	if (gpFile)
	{
		//fprintf(gpFile, "Log file closed Succesfully");
		fclose(gpFile);
		gpFile = NULL;
	}

	TimerQueryRelease();

	DeleteAntTweakBar();

	deleteObjects();
	
	deleteFontBuffer();

	deleteQuad();

	deleteAtlas();

	deletePixels();

	// bit mask shader program

	deleteVoxels();

	deleteVoxelVisualizer();

	deleteDepthVisualization();

	TileMapRelease();
	
	deleteSpotMap();
	
	deleteMipmaps();

	deleteEnvMap();

	deleteGBuffer();

	deleteToneMap();

	deleteIndirectLight_original();

	deleteIndirectLight_texarray();

	deleteIndirectLight_compute();
	
	deleteFilter();

	DeleteSamplers();
	
	deleteShaderPool();

	deleteCone();
	
} // END OF UNINITIALIZE
