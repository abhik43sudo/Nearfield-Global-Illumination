#include "Camera.h"

#include "glm/gtc/matrix_transform.hpp" // for glm::translate, glm::rotate, glm::scale
#include "glm/gtx/transform2.hpp" // for glm::lookAt

Camera::Camera()
{ 
   // debug
   //fprintf(gpFile, "Entering  Camera::Camera()\n");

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

   // debug
   //fprintf(gpFile, "Exitting  Camera::Camera()\n");
}


Camera::~Camera()
{
   //fprintf(gpFile, "Exitting Camera::Camera()\n");

   //if (gpFile)
   //fclose(gpFile);
}

void Camera::setFovH(float newFovH)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setFovH(float newFovH)\n");

   setPerspectiveFrustum(newFovH, mAspect, mFrustum.zNear, mFrustum.zFar);

   //fprintf(gpFile, "Exitting Camera::setFovH(float newFovH)\n");
}

void Camera::setZNear(float newZNear)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setZNear(float newZNear)\n");

   setPerspectiveFrustum(mFovh, mAspect, newZNear, mFrustum.zFar);

   //fprintf(gpFile, "Exitting Camera::setZNear(float newZNear)\n");
}

void Camera::setPerspectiveFrustum(GLfloat fovh, GLfloat aspect, GLfloat zNear, GLfloat zFar)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setPerspectiveFrustum(...)\n");

   //mFrustum.top    = tan(fovy * PI / 360.0f) * zNear;
   //mFrustum.bottom = -mFrustum.top;
   //mFrustum.left   = mAspect * mFrustum.bottom;
   //mFrustum.right  = mAspect * mFrustum.top;
   
   // Update frustum data
   this->mAspect = aspect;
   this->mFovh   = fovh;

   mFrustum.right    = tan(fovh * F_PI / 360.0f) * zNear;
   mFrustum.left     = -mFrustum.right;
   mFrustum.top      = mFrustum.right / aspect;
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

void Camera::setOrthographicFrustum(GLfloat left, GLfloat right,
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

void Camera::updateViewProjectionMatrix()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updateViewProjectionMatrix()\n");

   mViewProjMatrix = mProjectionMatrix * mViewMatrix;
   mViewProjectionToUnitMatrix = glm::translate(glm::mat4(1.0), glm::vec3(0.5f, 0.5f, 0.5f))  * glm::scale(glm::mat4(1.0), glm::vec3(0.5f, 0.5f, 0.5f)) *  mProjectionMatrix * mViewMatrix;
   mInverseViewProjectionToUnitMatrix = glm::inverse(mViewProjectionToUnitMatrix);

   updatePixelSize();

   //fprintf(gpFile, "Exitting Camera::updateViewProjectionMatrix()\n");
}

void Camera::updatePixelSize()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updatePixelSize()\n");

   // camera and pixel sizes
   //float windowPixelSize  = mFrustum.width / Scene::Instance()->getWindowWidth();

   //cout << endl << endl << "WINDOW PIXEL SIZE INFO " << endl << endl ;
   //cout << "windowPixelSize " << windowPixelSize << endl;
      
   // pixelSide / zNear =
   //mPixelSide_zNear = windowPixelSize / mFrustum.zNear;

   //fprintf(gpFile, "Exitting Camera::updatePixelSize()\n");
}

void Camera::updateViewMatrix(glm::vec3 mEye, glm::vec3 target, glm::vec3 up)
{
   mViewMatrix = glm::lookAt(mEye,
      target,
      up);

   updateInverseViewMatrix();
   updateViewProjectionMatrix();
}

void Camera::updateViewMatrix()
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


void Camera::updateInverseViewMatrix()
{
   // debug
   //fprintf(gpFile, "Entering Camera::updateInverseViewMatrix()\n");

   mInverseViewMatrix = glm::inverse(mViewMatrix);

   //fprintf(gpFile, "Exitting Camera::updateInverseViewMatrix()\n");
}

void Camera::enableOrthogonalViews()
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


void Camera::setUserPosition(float x, float y, float z)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setUserPosition(float x, float y, float z)\n");

   mUserPosition.x = x;
   mUserPosition.y = y;
   mUserPosition.z = z;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setUserPosition(float x, float y, float z)\n");
}

void Camera::setUserPosition(glm::vec3 newP)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setUserPosition(glm::vec3 newP)\n");

   setUserPosition(newP.x, newP.y, newP.z);

   //fprintf(gpFile, "Exitting Camera::setUserPosition(glm::vec3 newP)\n");
}

void Camera::setAngleX(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleX(GLfloat angle)\n");

   mAngleX = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleX(GLfloat angle)\n");
}

void Camera::setAngleY(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleY(GLfloat angle)\n");

   mAngleY = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleY(GLfloat angle)\n");
}

void Camera::setAngleZ(GLfloat angle)
{
   // debug
   //fprintf(gpFile, "Entering Camera::setAngleZ(GLfloat angle)\n");

   mAngleZ = angle;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::setAngleZ(GLfloat angle)\n");
}



void Camera::move(GLfloat deltaX, GLfloat deltaY, GLfloat deltaZ)
{
   // debug
   //fprintf(gpFile, "Entering Camera::move(...)\n");

   mUserPosition += deltaZ * glm::vec3(mViewDir);
   mUserPosition += deltaY * glm::vec3(m_local_yAxis);
   mUserPosition += deltaX * glm::vec3(m_local_xAxis);

   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::move(...)\n");
}

void Camera::modifyAngleX(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleX(GLfloat delta)\n");

   mAngleX += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleX(GLfloat delta)\n");
}

void Camera::modifyAngleY(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleY(GLfloat delta)\n");

   mAngleY += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleY(GLfloat delta)\n");
}
void Camera::modifyAngleZ(GLfloat delta)
{
   // debug
   //fprintf(gpFile, "Entering Camera::modifyAngleZ(GLfloat delta)\n");

   mAngleZ += delta;
   updateViewMatrix();

   //fprintf(gpFile, "Exitting Camera::modifyAngleZ(GLfloat delta)\n");
}



glm::vec3 Camera::getTarget() const
{
   // debug
   //fprintf(gpFile, "Entering Camera::getTarget()\n");
   //fprintf(gpFile, "Exitting Camera::getTarget()\n");

   return glm::vec3(mEye+mViewDir);
}

/*void Camera::updatePerspectiveFrustum(GLfloat aspect)
{
   setPerspectiveFrustum(this->fovh, aspect, this->zNear, this->zFar)
}*/

/*void Camera::print()
{
   cout << "Camera Eye:       " << mEye.x << " " << mEye.y << " " << mEye.z << endl;
   cout << "Camera View Dir:  " << mViewDir.x << " " << mViewDir.y << " " << mViewDir.z << endl;

   cout << "Camera angle X:   " << mAngleX << endl;
   cout << "Camera angle Y:   " << mAngleY << endl;
   cout << "Camera angle Z:   " << mAngleZ << endl;

   cout << "View Matrix: " << endl;
   coutMatrix(mViewMatrix);
}*/
