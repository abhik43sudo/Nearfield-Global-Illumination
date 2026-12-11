/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef SPOTLIGHT_H
#define SPOTLIGHT_H

glm::mat4 temp = glm::mat4(1.0);
glm::mat4 mScaleBiasMatrix = glm::translate(temp, glm::vec3(0.5f, 0.5f, 0.5f)) * glm::scale(temp, glm::vec3(0.5f, 0.5f, 0.5f));


GLint  mNumSceneLights;

struct sLight 
{
   glm::vec3 mWorldPosition;
   glm::vec3 mI; // [candela] rgb

   // Scale factors for attenuation
   // att = 1.0 / ( constScale + quadrScale * d * d)
   GLfloat mConstantAttenuation;  
   GLfloat mQuadraticAttenuation; 

   GLfloat zNear;
   GLfloat mPixelSide; ///< depends on frustum (cone angle and zNear) and SceneMap resolution
   GLfloat mPixelSide_zNear; ///< = pixelSide / zNear
   GLfloat mPixelDiag; ///< the diagonal of a pixel with sides pixelSide
   GLfloat mPixelDiag_zNear; ///< = pixelDiag / zNear

   glm::mat4 mMapLookupMatrix; ///< For shadow mapping (shader)
   glm::mat4 mLightViewMatrix; ///< For shadow mapping (rendering of shadow map)
   glm::mat4 mInverseLightViewMatrix;
   glm::mat4 mLightProjMatrix;

   bool mChanged;

   glm::vec4 m_local_xAxis_sLight; ///< scenelight camera right vector
   glm::vec4 m_local_yAxis_sLight; ///< scenelight camera up vector
   glm::vec4 m_local_zAxis_sLight; ///< scenelight camera -viewDir vector

   GLfloat mAngleX_sLight, mAngleY_sLight, mAngleZ_sLight; ///< defines scenelight direction
   glm::vec3 mSceneLightDirection; ///< Axis of the cone of light (normalized)

   GLfloat mCutoffAngle;   ///< In degrees. Cone's apex angle is 2*cutoffAngle.
   GLfloat mCosCutoff; ///< cosinus of (outer) cutoff angle
   GLfloat mInnerCosCutoff; ///< cosinus of (inner) cutoff angle
   GLfloat mExponent; ///< controls how concentrated the light is

   GLfloat mSolidAngle; ///< solid angle of scenelight light cone, computed from cutoffAngle
};

sLight sceneLight[MAX_LIGHTS];


GLint getNumSceneLights(GLvoid)                                 { return mNumSceneLights; }

glm::mat4& getSceneLightProjectionMatrix(GLint index)           { return sceneLight[index].mLightProjMatrix; }

glm::mat4& getSceneLightViewMatrix(GLint index)                 { return sceneLight[index].mLightViewMatrix; }

glm::mat4& getSceneLightInverseViewMatrix(GLint index)          { return sceneLight[index].mInverseLightViewMatrix; }

glm::vec3& getSceneLightI(GLint index)                          { return sceneLight[index].mI; };

GLfloat getSceneLightConstantAttenuation(GLint index)           { return sceneLight[index].mConstantAttenuation; }

GLfloat getSceneLightQuadraticAttenuation(GLint index)          { return sceneLight[index].mQuadraticAttenuation; }

GLfloat getSceneLightCosCutoffAngle(GLint index)                { return sceneLight[index].mCosCutoff; } // outer

GLfloat getSceneLightInnerCosCutoffAngle(GLint index)           { return sceneLight[index].mInnerCosCutoff; }

GLfloat getSceneLightExponent(GLint index)                      { return sceneLight[index].mExponent; }

glm::vec3& getSceneLightSceneDirection(GLint index)              { return sceneLight[index].mSceneLightDirection; }

glm::vec3& getSceneLightPosition(GLint index)                   { return sceneLight[index].mWorldPosition; }

glm::mat4& getSceneLightMapLookupMatrix(GLint index)            { return sceneLight[index].mMapLookupMatrix; }

GLfloat getSceneLightPixelSide_zNear(GLint index)               { return sceneLight[index].mPixelSide_zNear; }

GLfloat  getSceneLightAngleX(GLint index)                       { return sceneLight[index].mAngleX_sLight; }

GLfloat  getSceneLightAngleY(GLint index)                       { return sceneLight[index].mAngleY_sLight; }

GLfloat  getSceneLightAngleZ(GLint index)                       { return sceneLight[index].mAngleZ_sLight; }


void setSceneLightCutoffAngle(GLfloat angle, GLint index)
{
   void updateSceneLightProjMatrix(GLint index);
   
   sceneLight[index].mCutoffAngle = angle;
   sceneLight[index].mCosCutoff = cos(angle / 180.0f * F_PI);
   sceneLight[index].mInnerCosCutoff = cos(angle * 0.95f / 180.0f * F_PI);
   sceneLight[index].mSolidAngle = 2.0f * F_PI * ( 1.0f - sceneLight[index].mCosCutoff);
   updateSceneLightProjMatrix(index);
}

void setSceneLightExponent(GLfloat e, GLint index) { sceneLight[index].mExponent = e; }

void updateSceneLightMapLookupMatrix(GLint index)
{
   // compose matrix from scale-bias + perspective + view
   sceneLight[index].mMapLookupMatrix = mScaleBiasMatrix * sceneLight[index].mLightProjMatrix * sceneLight[index].mLightViewMatrix;
   sceneLight[index].mChanged = true;

   // debug
   //fprintf(gpFile, "\n");
   //fprintf(gpFile, "Light Map Lookup Matrix-\n");
   //coutMatrixglm(mMapLookupMatrix);
   //fprintf(gpFile, "\n");
}

GLfloat getSceneLightFrustumRight(GLint index) { return tan(sceneLight[index].mCutoffAngle * F_PI / 180.0f) * sceneLight[index].zNear; }

void updateSceneLightPixelSide(GLint index)
{
   GLfloat right = getSceneLightFrustumRight(index);

   sceneLight[index].mPixelSide = 2 * right / SPOTMAP_RESOLUTION;
      
   // mPixelSide / zNear =
   sceneLight[index].mPixelSide_zNear = sceneLight[index].mPixelSide / sceneLight[index].zNear;

   sceneLight[index].mPixelDiag = sqrt(2.0f) * sceneLight[index].mPixelSide;
   sceneLight[index].mPixelDiag_zNear = sqrt(2.0f) * sceneLight[index].mPixelSide_zNear;
}

void updateSceneLightProjMatrix(GLint index)
{
   // assume aspect = 1.0, i.e. a square texture shadow map
   //NOTE - for perspective modifting value of zNear to upper value giving shadow results
   sceneLight[index].mLightProjMatrix = glm::perspective(sceneLight[index].mCutoffAngle * 2.0f, 1.0f, sceneLight[index].zNear, 20.0f);

   //sceneLight[index].mLightProjMatrix = glm::perspective(45.0f, 1.0f, sceneLight[index].zNear, 1000.0f);

   // NOTE - Using orthographic projection instead of perspective makes the depth rendered scene visible
   //sceneLight[index].mLightProjMatrix   = glm::frustum(-2.0f, 2.0f, -2.0f, 2.0f, 2.0f, 1000.0f);
   

   updateSceneLightMapLookupMatrix(index);
   updateSceneLightPixelSide(index);

   // debug
   /*fprintf(gpFile, "\n");
   fprintf(gpFile, "Light Projection Matrix-\n");
   coutMatrixglm(mLightProjMatrix);
   fprintf(gpFile, "\n");*/
}


void updateLightViewMatrix(GLint index)
{
   // code

   /*glm::mat4 rotationMatrix;
   rotationMatrix           = glm::rotate(glm::mat4(1.0), -sceneLight[index].mAngleZ_sLight, WORLD_ZAXIS);
   rotationMatrix           = glm::rotate(rotationMatrix, -sceneLight[index].mAngleY_sLight, WORLD_YAXIS);
   rotationMatrix           = glm::rotate(rotationMatrix, -sceneLight[index].mAngleX_sLight, WORLD_XAXIS);
   sceneLight[index].m_local_xAxis_sLight     = rotationMatrix * glm::vec4(WORLD_XAXIS, 0.0f);
   sceneLight[index].m_local_yAxis_sLight     = rotationMatrix * glm::vec4(WORLD_YAXIS, 0.0f);
   sceneLight[index].m_local_zAxis_sLight     = rotationMatrix * glm::vec4(WORLD_ZAXIS, 0.0f);
   sceneLight[index].mSceneLightDirection           = glm::normalize(glm::vec3(-sceneLight[index].m_local_zAxis_sLight));
   */

   sceneLight[index].mSceneLightDirection           = glm::normalize(glm::vec4(getSceneLightSceneDirection(index), 0.0f));

   sceneLight[index].mLightViewMatrix         = glm::lookAt(sceneLight[index].mWorldPosition, sceneLight[index].mWorldPosition + sceneLight[index].mSceneLightDirection, glm::vec3(sceneLight[index].m_local_yAxis_sLight));

   sceneLight[index].mInverseLightViewMatrix  = glm::inverse(sceneLight[index].mLightViewMatrix);

   // debug
   /*fprintf(gpFile, "\n");
   fprintf(gpFile, "Light View Matrix-\n");
   coutMatrixglm(mLightViewMatrix);
   fprintf(gpFile, "\n");
   
   // debug
   fprintf(gpFile, "\n");
   fprintf(gpFile, "Light Inverse View Matrix-\n");
   coutMatrixglm(mInverseLightViewMatrix);
   fprintf(gpFile, "\n");*/

   updateSceneLightMapLookupMatrix(index);
}

void setupSceneLightMatrices(glm::vec3 worldPosition,
                           glm::vec3 I,
                           GLfloat cutoffAngle,
                           GLfloat spotExponent, 
                           GLfloat constantAttenuation,
                           GLfloat quadraticAttenuation,
                           GLfloat angleX, GLfloat angleY, GLfloat angleZ,
                           glm::vec3 spotDirection,
                           GLint index)
{
   sceneLight[index].mWorldPosition            = worldPosition;
   sceneLight[index].mI                        = I;
   sceneLight[index].mConstantAttenuation      = constantAttenuation;
   sceneLight[index].mQuadraticAttenuation     = quadraticAttenuation;
   sceneLight[index].mAngleX_sLight            = angleX;
   sceneLight[index].mAngleY_sLight            = angleY;
   sceneLight[index].mAngleZ_sLight            = angleZ;

   sceneLight[index].zNear = 0.01f;

   // debug
   //fprintf(gpFile, "\n");
   //fprintf(gpFile, "Scene Light Attributes...\n");
   //fprintf(gpFile, "World Position X\t%f\tY\t%f\tZ\t%f\n",  worldPosition.x, worldPosition.y, worldPosition.z);
   //fprintf(gpFile, "I X\t%f\tY\t%f\tZ\t%f\n",               I.x, I.y, I.z);
   //fprintf(gpFile, "Cutoff Angle %f\n",                     cutoffAngle);
   //fprintf(gpFile, "Scene Exponent %f\n",                    spotExponent);
   //fprintf(gpFile, "Constant Attenuation %f\n",             constantAttenuation);
   //fprintf(gpFile, "Constant Attenuation %f\n",             quadraticAttenuation);
   //fprintf(gpFile, "angle X %f\n",                          angleX);
   //fprintf(gpFile, "angle Y %f\n",                          angleY);
   //fprintf(gpFile, "angle Z %f\n",                          angleZ);

   //fprintf(gpFile, "\n");

   setSceneLightCutoffAngle(cutoffAngle, index);
   setSceneLightExponent(spotExponent, index);

   sceneLight[index].mChanged = true;

   // init local light coordinate system
   sceneLight[index].m_local_xAxis_sLight = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
   sceneLight[index].m_local_yAxis_sLight = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
   sceneLight[index].m_local_zAxis_sLight = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

   // standard scenelight light's cone points along negative z-axis
   sceneLight[index].mSceneLightDirection = glm::vec3(-sceneLight[index].m_local_zAxis_sLight);
   //sceneLight[index].mSceneLightDirection = spotDirection;
   


   updateLightViewMatrix(index);
   updateSceneLightProjMatrix(index);
}

void prepareSceneLight(SceneLightData *scenelight, unsigned int index)
{
   // code

   // debug
   //fprintf(gpFile, "SceneLight - Scene Light Index - %d\n", index);

	setupSceneLightMatrices(scenelight->position,
                        scenelight->I,
                        scenelight->cutoffAngle,
                        scenelight->spotExponent,
                        scenelight->constantAttenuation,
                        scenelight->quadraticAttenuation,
                        scenelight->angleX,
                        scenelight->angleY,
                        scenelight->angleZ,
                        scenelight->spotDirection,
                        index);
}

void updateSceneLight(SceneLightData *scenelight, unsigned int index)
{
   // code

   sceneLight[index].mWorldPosition              = scenelight->position;
   sceneLight[index].mI                          = scenelight->I;
   sceneLight[index].mConstantAttenuation        = scenelight->constantAttenuation;
   sceneLight[index].mQuadraticAttenuation       = scenelight->quadraticAttenuation;
   sceneLight[index].mAngleX_sLight              = scenelight->angleX;
   sceneLight[index].mAngleY_sLight              = scenelight->angleY;
   sceneLight[index].mAngleZ_sLight              = scenelight->angleZ;
   sceneLight[index].mSceneLightDirection        = scenelight->spotDirection;
   sceneLight[index].mCosCutoff                  = scenelight->cutoffAngle;
   sceneLight[index].mExponent                   = scenelight->spotExponent;

   sceneLight[index].m_local_xAxis_sLight = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
   sceneLight[index].m_local_yAxis_sLight = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
   sceneLight[index].m_local_zAxis_sLight = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

   updateLightViewMatrix(index);
   updateSceneLightProjMatrix(index);
}


GLvoid getSceneLight(GLint index, SceneLightData *scenelight)
{
   scenelight->position                = sceneLight[index].mWorldPosition;
	scenelight->I                       = sceneLight[index].mI;
   scenelight->constantAttenuation     = sceneLight[index].mConstantAttenuation;
	scenelight->quadraticAttenuation    = sceneLight[index].mQuadraticAttenuation;
	scenelight->angleX                  = sceneLight[index].mAngleX_sLight;
	scenelight->angleY                  = sceneLight[index].mAngleY_sLight;
	scenelight->angleZ                  = sceneLight[index].mAngleZ_sLight;
	scenelight->spotDirection           = sceneLight[index].mSceneLightDirection;
   scenelight->cutoffAngle             = sceneLight[index].mCosCutoff;
	scenelight->spotExponent            = sceneLight[index].mExponent;
}

#endif