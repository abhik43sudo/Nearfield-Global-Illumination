/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



/* 
 * Voxel Camera
 * Using glm exclusievely for this
 *
 */


#include "glm/glm.hpp"                    // OpenGL Mathematics Library
#include "glm/gtc/matrix_transform.hpp"   // for glm::translate, glm::rotate, glm::scale
#include "glm/gtx/transform2.hpp"         // for glm::lookAt


#ifndef F_PI
#define F_PI 3.1415926535897932384626433832795f
#endif

#ifndef VOXELCAMERA_H
#define VOXELCAMERA_H

#ifndef WORLD_XAXIS
#define WORLD_XAXIS glm::vec3(1.0, 0.0, 0.0)
#endif

#ifndef WORLD_YAXIS
#define WORLD_YAXIS glm::vec3(0.0, 1.0, 0.0)
#endif

#ifndef WORLD_ZAXIS
#define WORLD_ZAXIS glm::vec3(0.0, 0.0, 1.0)
#endif


// Standard mode (looking around)
GLfloat mAngleX;    ///< Angle of rotation in degrees
GLfloat mAngleY;    ///< Angle of rotation in degrees
GLfloat mAngleZ;    ///< Angle of rotation in degrees

glm::vec4 mEye;
glm::vec4 mViewDir;
glm::vec3 mUserPosition;

glm::vec4 m_local_xAxis; ///< camera right vector
glm::vec4 m_local_yAxis; ///< camera up vector
glm::vec4 m_local_zAxis; ///< camera -viewDir vector

/// structure that defines the camera frustum parameters
struct Frustum
{
    GLfloat left;
    GLfloat right;
    GLfloat bottom;
    GLfloat top;
    GLfloat zNear;
    GLfloat zFar;
    GLfloat width;  // right - left
    GLfloat height; // top   - bottom
    GLfloat zRange; // zFar  - zNear
};

Frustum mFrustum;

// Matrices for this camera
glm::mat4 mViewMatrix;
glm::mat4 mInverseViewMatrix;
glm::mat4 mProjectionMatrix; 
glm::mat4 mViewProjMatrix;
glm::mat4 mViewProjectionToUnitMatrix;
glm::mat4 mInverseViewProjectionToUnitMatrix;

// Matrices for orthogonal cameras
bool mOrthogonalComputationEnabled;
glm::mat4 mViewMatrixOrthogonalX;
glm::mat4 mViewMatrixOrthogonalY;
glm::mat4 mInverseViewMatrixOrthogonalX;
glm::mat4 mInverseViewMatrixOrthogonalY;

GLfloat mDistanceToFrustumCenter;

GLfloat mAspect, mFovh;

void updatePixelSize()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updatePixelSize()\n");

   // camera and pixel sizes
   //float windowPixelSize  = mFrustum.width / WindowWidth;

   //cout << endl << endl << "WINDOW PIXEL SIZE INFO " << endl << endl ;
   //cout << "windowPixelSize " << windowPixelSize << endl;
      
   // pixelSide / zNear =
   //mPixelSide_zNear = windowPixelSize / mFrustum.zNear;

   //fprintf(gpFile, "Exitting Camera::updatePixelSize()\n");
}

void updateViewProjectionMatrix()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updateViewProjectionMatrix()\n");

   mViewProjMatrix = mProjectionMatrix * mViewMatrix;
   mViewProjectionToUnitMatrix = glm::translate(glm::mat4(1.0), glm::vec3(0.5f, 0.5f, 0.5f))  * glm::scale(glm::mat4(1.0), glm::vec3(0.5f, 0.5f, 0.5f)) *  mProjectionMatrix * mViewMatrix;
   mInverseViewProjectionToUnitMatrix = glm::inverse(mViewProjectionToUnitMatrix);

   updatePixelSize();

   //fprintf(gpFile, "Exitting Camera::updateViewProjectionMatrix()\n");
}

void updateInverseViewMatrix()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updateInverseViewMatrix()\n");

   mInverseViewMatrix = glm::inverse(mViewMatrix);

   //fprintf(gpFile, "Exitting Camera::updateInverseViewMatrix()\n");
}


void updateViewMatrix()
{
   // debug
   //fprintf(gpFile, "Exitting Camera::updateViewMatrix()\n");

   // update eye
   mEye = glm::vec4(mUserPosition, 0);
               
   // update viewing direction and view matrix
   glm::mat4 rotationMatrix; 
   rotationMatrix = glm::rotate(glm::mat4(1.0), -mAngleZ, WORLD_ZAXIS);
   rotationMatrix = glm::rotate(rotationMatrix, -mAngleY, WORLD_YAXIS);
   rotationMatrix = glm::rotate(rotationMatrix, -mAngleX, WORLD_XAXIS);

   m_local_xAxis = rotationMatrix * glm::vec4(WORLD_XAXIS, 0.0f);
   m_local_yAxis = rotationMatrix * glm::vec4(WORLD_YAXIS, 0.0f);
   m_local_zAxis = rotationMatrix * glm::vec4(WORLD_ZAXIS, 0.0f);

   mViewDir = - m_local_zAxis;

   mViewMatrix = glm::lookAt(glm::vec3(mEye),
      glm::vec3(mEye + mViewDir),
      glm::vec3(m_local_yAxis));



   updateInverseViewMatrix();

   if(mOrthogonalComputationEnabled)
   {
      glm::vec4 t = mEye + mDistanceToFrustumCenter * mViewDir;

      mViewMatrixOrthogonalX = mViewMatrix
         * glm::translate(glm::vec3(t))
         * glm::rotate(glm::mat4(1.0), -90.0f, glm::vec3(m_local_yAxis))
         * glm::translate(glm::vec3(-t));

      mViewMatrixOrthogonalY = mViewMatrix
         * glm::translate(glm::vec3(t))
         * glm::rotate(glm::mat4(1.0), 90.0f, glm::vec3(m_local_xAxis))
         * glm::translate(glm::vec3(-t));


      mInverseViewMatrixOrthogonalX = glm::inverse(mViewMatrixOrthogonalX);
      mInverseViewMatrixOrthogonalY = glm::inverse(mViewMatrixOrthogonalY);

   }

   updateViewProjectionMatrix();

   //fprintf(gpFile, "Exitting Camera::updateViewMatrix()\n");
}


void enableOrthogonalViews()
{
   // debug
   //fprintf(gpFile, "Entering Camera::enableOrthogonalViews()\n");

   if(!mOrthogonalComputationEnabled)
   {
      mOrthogonalComputationEnabled = true;
      mViewMatrixOrthogonalX = glm::mat4(1.0);
      mViewMatrixOrthogonalY = glm::mat4(1.0);
      updateViewMatrix();
   }

   //fprintf(gpFile, "Exitting Camera::enableOrthogonalViews()\n");
}


void setUserPosition(float x, float y, float z)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setUserPosition(float x, float y, float z)\n");

   mUserPosition.x = x;
   mUserPosition.y = y;
   mUserPosition.z = z;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setUserPosition(float x, float y, float z)\n");
}

void setUserPosition(glm::vec3 newP)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setUserPosition(glm::vec3 newP)\n");

   setUserPosition(newP.x, newP.y, newP.z);

   //fprintf(gpFile, "Exitting Camera::setUserPosition(glm::vec3 newP)\n");
}

void setAngleX(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleX(GLfloat angle)\n");

   mAngleX = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleX(GLfloat angle)\n");
}

void setAngleY(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleY(GLfloat angle)\n");

   mAngleY = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleY(GLfloat angle)\n");
}

void setAngleZ(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleZ(GLfloat angle)\n");

   mAngleZ = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleZ(GLfloat angle)\n");
}


void move(GLfloat deltaX, GLfloat deltaY, GLfloat deltaZ)
{
   // debug
   //fprintf(gpFile, "Entering Camera::move(...)\n");

   mUserPosition += deltaZ * glm::vec3(mViewDir);
   mUserPosition += deltaY * glm::vec3(m_local_yAxis);
   mUserPosition += deltaX * glm::vec3(m_local_xAxis);

   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::move(...)\n");
}

void modifyAngleX(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleX(GLfloat delta)\n");

   mAngleX += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleX(GLfloat delta)\n");
}

void modifyAngleY(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleY(GLfloat delta)\n");

   mAngleY += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleY(GLfloat delta)\n");
}

void modifyAngleZ(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleZ(GLfloat delta)\n");

   mAngleZ += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleZ(GLfloat delta)\n");
}

glm::vec3 getTarget()
{
   // debug
   //fprintf(gpFile, "Entering Camera::getTarget()\n");
   //fprintf(gpFile, "Exitting Camera::getTarget()\n");

   return glm::vec3(mEye+mViewDir);
}


void setOrthographicFrustum(GLfloat left, GLfloat right,
                                          GLfloat bottom, GLfloat top,
                                          GLfloat zNear, GLfloat zFar)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setOrthographicFrustum(...)\n");

   mFrustum.left   = left;
   mFrustum.right  = right;
   mFrustum.bottom = bottom;
   mFrustum.top    = top;
   mFrustum.zNear  = zNear;
   mFrustum.zFar   = zFar;
   mFrustum.width  = right - left;
   mFrustum.height = top   - bottom;
   mFrustum.zRange = zFar  - zNear;


   mProjectionMatrix = glm::ortho(mFrustum.left, mFrustum.right,
                                 mFrustum.bottom, mFrustum.top,
                                 mFrustum.zNear, mFrustum.zFar);


   mDistanceToFrustumCenter = mFrustum.zNear + mFrustum.zRange / 2.0f;

   updateViewProjectionMatrix();

   //fprintf(gpFile, "Exitting Camera::setOrthographicFrustum(...)\n");
}

void setPerspectiveFrustum(GLfloat fovh, GLfloat aspect, GLfloat zNear, GLfloat zFar)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setPerspectiveFrustum(...)\n");

   //mFrustum.top    = tan(fovy * PI / 360.0f) * zNear;
   //mFrustum.bottom = -mFrustum.top;
   //mFrustum.left   = mAspect * mFrustum.bottom;
   //mFrustum.right  = mAspect * mFrustum.top;
   
   // Update frustum data
   mAspect = aspect;
   mFovh   = fovh;

   mFrustum.right    =  tan(fovh * F_PI / 360.0f) * zNear;
   mFrustum.left     = -mFrustum.right;
   mFrustum.top      =  mFrustum.right / aspect;
   mFrustum.bottom   = -mFrustum.top;

   mFrustum.zNear  = zNear;
   mFrustum.zFar   = zFar;
   mFrustum.width  = mFrustum.right - mFrustum.left;
   mFrustum.height = mFrustum.top   - mFrustum.bottom;
   mFrustum.zRange = mFrustum.zFar  - mFrustum.zNear;

   mProjectionMatrix = glm::frustum(mFrustum.left, mFrustum.right,
                                   mFrustum.bottom, mFrustum.top,
                                   mFrustum.zNear, mFrustum.zFar);


   updateViewProjectionMatrix();

   //fprintf(gpFile, "Exitting Camera::setPerspectiveFrustum(...)\n");
}

void setFovH(float newFovH)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setFovH(float newFovH)\n");

   setPerspectiveFrustum(newFovH, mAspect, mFrustum.zNear, mFrustum.zFar);

   //fprintf(gpFile, "Exitting Camera::setFovH(float newFovH)\n");
}

void setZNear(float newZNear)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setZNear(float newZNear)\n");

   setPerspectiveFrustum(mFovh, mAspect, newZNear, mFrustum.zFar);

   //fprintf(gpFile, "Exitting Camera::setZNear(float newZNear)\n");
}


void initializeVoxelCamera(void)
{
   mDistanceToFrustumCenter = 2.0; // some default value for perspective projection

   mOrthogonalComputationEnabled = false;

   // init local camera coordinate system 
   m_local_xAxis = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
   m_local_yAxis = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
   m_local_zAxis = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

   mViewMatrix = glm::mat4(1.0); // identity

   // standard cam sits in origin and looks along negative z-axis
   mEye = glm::vec4(0, 0, 0, 1);
   mUserPosition = glm::vec3(0);
   mViewDir = -m_local_zAxis;

   setAngleX(0.0f);
   setAngleY(0.0f);
   setAngleZ(0.0f);
}

   glm::mat4& getViewMatrix()
   { return mViewMatrix; }
   glm::mat4& getInverseViewMatrix() 
   { return mInverseViewMatrix; }
   glm::mat4& getViewProjectionMatrix() // projection * view
   { return mViewProjMatrix; }
   GLfloat* getProjectionMatrix() 
   { return &mProjectionMatrix[0][0]; }
   glm::mat4& getViewProjectionToUnitMatrix() 
   { return mViewProjectionToUnitMatrix; } 
   glm::mat4& getInverseViewProjectionToUnitMatrix() 
   { return mInverseViewProjectionToUnitMatrix; } 
   glm::vec3 getViewDirection()
   { return glm::vec3(mViewDir); }
   
   Frustum& getFrustum() { return mFrustum; }
   
#endif
