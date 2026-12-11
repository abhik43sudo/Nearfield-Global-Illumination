/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef UTIL_HEADER_H
#define UTIL_HEADER_H

#include "glm/glm.hpp"                    // OpenGL Mathematics Library
#include "glm/gtc/matrix_transform.hpp"   // for glm::translate, glm::rotate, glm::scale
#include "glm/gtx/transform2.hpp"         // for glm::lookAt
#include "glm/gtc/type_ptr.hpp"

using namespace vmath;

FILE *gpFile = NULL;
FILE *objlog = NULL;

enum
{
	AMC_ATTRIBUTE_POSITION = 0,
	AMC_ATTRIBUTE_COLORS,
	AMC_ATTRIBUTE_NORMALS,
	AMC_ATTRIBUTE_TANGENTS,
	AMC_ATTRIBUTE_TEXCOORD0,
	AMC_ATTRIBUTE_ATLAS_TEXCOORD,
	AMC_ATTRIBUTE_INSTANCE
};

GLint WindowWidth;
GLint WindowHeight;

mat4 PerspectiveProjectionMatrix;

struct PointLight
{
	glm::vec3 I;
	glm::vec3 position;
	GLfloat constantAttenuation;
   GLfloat linearAttenuation;
	GLfloat quadraticAttenuation;
   unsigned int radius;
};


struct PointLightData : PointLight
{
   GLfloat angleX;
   GLfloat angleY;
   GLfloat angleZ;
};

struct SceneLightData : PointLight
{
	// angles defining spot direction 
   // (default: (0, 0, -1), 
   // (rotate by these angles to get the spot direction)
   GLfloat angleX;
   GLfloat angleY;
   GLfloat angleZ;

   GLfloat cutoffAngle;
   GLfloat spotExponent;
   glm::vec3 spotDirection;
};

/// Defines a camera pose.
struct Pose
{
   glm::vec3 userPosition;
   glm::vec3 viewDirection;
   glm::vec3 upVector;
   float angleX;
   float angleY;
   float angleZ;
};

/// Defines the properties of the scene camera
struct CameraData
{
   std::vector<Pose> poses;
   int currentPoseIndex;

   float fovh;
   float aspect;
   float zNear;
   float zFar;
};


GLfloat   mIndirectLightScaleFactor;  	//scales brightness
GLint     mNumRays;
GLfloat   mDistanceThresholdScale;  	// Offsets for voxel intersection
bool      normalCheckForLightLookup;
GLint     mRandomPatternSize;   		// random texture
GLint 	 mMaxMipmapLevel;
GLfloat   mVoxelOffsetCosThetaScale; 	// Offsets for voxel intersection
GLfloat   mVoxelOffsetNormalScale; 		// Offsets for voxel intersection
GLfloat   mSamplingSequence[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   mRadius;
GLint     mNumSteps;
GLfloat   mSpread;
bool      mUseRandomRays;
GLfloat   mOcclusionStrength;
GLfloat   mEnvMapBrightness;

PointLightData spot;

#define MAX_LIGHTS            10
#define NUM_DEFAULT_LIGHTS    1
#define SLICES 					50
#define STACKS 					50
#define RADIUS 					1.0f

// Cone

#define CONE_SLICES 10
#define CONE_STACKS 10
#define CONE_RADIUS 1.0
#define CONE_HEIGHT 1.0


#define SPOTMAP_RESOLUTION          2048
#define SPOT_SHADOWMAP_RESOLUTION   2048

// Resolution of tiled shadow map. Resolution must be power of two and square, since quad-tree  
// for managing tiles will not work correctly otherwise.
#define POINT_SHADOWMAP_RESOLUTION 16384

// Maximum resolution of one tile within tiled shadow map. Resolution must be power of two and 
// square, since quad-tree for managing tiles will not work correctly otherwise. Furthermore
// resolution must be at least 16.
#define MAX_TILE_RES 4096

// Specifies how many levels the quad-tree for managing tiles within tiled shadow map should 
// have. The higher the value, the smaller the resolution of the smallest used tile will be.
// In the current configuration of 8192 resolution and 8 levels, the smallest tile will have 
// a resolution of 64. 16 is the smallest allowed value for the min tile resolution.
#define NUM_QUAD_TREE_LEVELS 8 

// Size of tile should not be changed since tileInfoGen.csh is assuming this value.
#define TILE_SIZE 16 

#define NUM_LIGHT_TYPES             2

#define MAX_NUM_CLIP_PLANES 6

#define SAFE_DELETE_ARRAY(x) { if(x) delete [] (x); (x) = NULL; }

#define SPOT_RADIUS 10

Camera* mCamera;
std::vector<Pose> mCameraPoses; ///< All saved scene camera poses.
int mCurrentCameraPoseIndex;
CameraData cameraData;

enum LIGHT_TYPE
{
   POINT_LIGHT = 0,
   SCENE_LIGHT,
   BOTH
};

Buffer b;

unsigned int mCurrentSceneLightIndex;

#endif