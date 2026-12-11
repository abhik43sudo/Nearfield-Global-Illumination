/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


/*    
 *    Point Light Shadow Mapping - Ref. - Omnidirectional Shadow Maps - Gpu Pro 4
 *                                 Here used Cube Map Based Shadow Maps from above ref.  
 *
 */

#ifndef POINTLIGHT_H
#define POINTLIGHT_H


unsigned int  mNumPointLights;

struct Aabb
{
    glm::vec3 mins, maxes;

    void Clear()
    {
        mins.x  = mins.y = mins.z   =  FLT_MAX;
        maxes.x = maxes.y = maxes.z = -FLT_MAX;
    }

    void Inflate(glm::vec3 &point)
    {
        // debug
        //fprintf(gpFile, "Inflate - \n");
        //fprintf(gpFile, "point x - %f\n", point.x);
        //fprintf(gpFile, "point y - %f\n", point.y);
        //fprintf(gpFile, "point z - %f\n", point.z);

        if(point.x < mins.x)
            mins.x = point.x;
        if(point.y < mins.y)
            mins.y = point.y;
        if(point.z < mins.z)
            mins.z = point.z;
        if(point.x > maxes.x)
            maxes.x = point.x;
        if(point.y > maxes.y)
            maxes.y = point.y;
        if(point.z > maxes.z)
            maxes.z = point.z;
    }
};

struct pLight 
{
   glm::vec3 mWorldPosition;
   glm::vec3 mI; // [candela] rgb

   // Scale factors for attenuation
   // att = 1.0 / ( constScale + quadrScale * d * d)
   GLfloat mConstantAttenuation;
   GLfloat mLinearAttenuation; 
   GLfloat mQuadraticAttenuation; 

   GLfloat zNear;

   glm::mat4 mViewMatrix; ///< For shadow mapping (rendering of shadow map)
   glm::mat4 mInverseViewMatrix;
   glm::mat4 mProjectionMatrix[2]; ///< tiled shadow projection matrices

   bool mChanged;

   glm::vec4 m_local_xAxis_pLight; ///< point camera right vector
   glm::vec4 m_local_yAxis_pLight; ///< point camera up vector
   glm::vec4 m_local_zAxis_pLight; ///< point camera -viewDir vector

   GLfloat mAngleX_pLight, mAngleY_pLight, mAngleZ_pLight; ///< defines spot direction

   // tiled map shadow
   
   glm::mat4 tiledShadowRotMatrices[4];

   glm::mat4 shadowViewProjMatrices[4];
   

   float lightArea;

   glm::vec2 invShadowMapSize;

   unsigned int radius;
};

pLight pointLight[MAX_LIGHTS];


glm::mat4 SetPerspective(glm::vec2 &fov, float n, float f)
{
   // code

   glm::mat4 matrix = glm::mat4(1.0f);

   float entries[16];

   // Load Identity
   memset(entries, 0, 16*sizeof(float));
   entries[0]  = 1.0f;
   entries[5]  = 1.0f;
   entries[10] = 1.0f;
   entries[15] = 1.0f;
    
   float left, right, top, bottom;
   top = n*tanf(DEG2RAD(fov.y)*0.5f);
   bottom = -top;
   right = n*tanf(DEG2RAD(fov.x)*0.5f);
   left = -right;
   memset(entries, 0, 16*sizeof(float));
    
   // error check
   if((left == right) || (top == bottom) || (n == f))
      return matrix; // return identity matrix as it is

   entries[0] = (2.0f*n)/(right-left);
   entries[5] = (2.0f*n)/(top-bottom);
   entries[8] = (right+left)/(right-left);
   entries[9] = (top+bottom)/(top-bottom);
   if(f >= 0.0f)
   {
      entries[10] = -(f+n)/(f-n);
      entries[14] = -(2.0f*f*n)/(f-n);
   }
   else
   {
      const float infiniteValue = 0.999f;	
      entries[10] = -infiniteValue;
      entries[14] = -2.0f*n*infiniteValue;
   }
   entries[11] = -1.0f;

   matrix = glm::make_mat4(entries);

   return matrix;
}

glm::mat4 Set  (  
               float entry0,   float entry1,   float entry2,   float entry3,
               float entry4,   float entry5,   float entry6,   float entry7,
               float entry8,   float entry9,   float entry10,  float entry11,
               float entry12,  float entry13,  float entry14,  float entry15
               )
{
   glm::mat4 matrix = glm::mat4(1.0);

   float entries[16];

   // Load Identity
   memset(entries, 0, 16*sizeof(float));
   entries[0]  = 1.0f;
   entries[5]  = 1.0f;
   entries[10] = 1.0f;
   entries[15] = 1.0f;

   // Set 
   entries[0]  = entry0;
   entries[1]  = entry1;
   entries[2]  = entry2;
   entries[3]  = entry3;
   entries[4]  = entry4;
   entries[5]  = entry5;
   entries[6]  = entry6;
   entries[7]  = entry7;
   entries[8]  = entry8;
   entries[9]  = entry9;
   entries[10] = entry10;
   entries[11] = entry11;
   entries[12] = entry12;
   entries[13] = entry13;
   entries[14] = entry14;
   entries[15] = entry15;

   // Convert to glm::mat4
   matrix = glm::make_mat4(entries);

   return matrix;
}

glm::mat4 SetRotationX(float angle)
{
    // code

    glm::mat4 matrix = glm::mat4(1.0f);

    float entries[16];

    // Load Identity
    
    memset(entries, 0, 16*sizeof(float));
    entries[0]  = 1.0f;
    entries[5]  = 1.0f;
    entries[10] = 1.0f;
    entries[15] = 1.0f;

    const float angleRad = DEG2RAD(angle);
    entries[5] = cos(angleRad);
    entries[6] = sin(angleRad);
    entries[9] = -entries[6];
    entries[10] = entries[5];

    matrix = glm::make_mat4(entries);

    return matrix;
  }

glm::mat4 SetRotationY(float angle)
{
    // code

    glm::mat4 matrix = glm::mat4(1.0f);

    float entries[16];

    // Load Identity
    
    memset(entries, 0, 16*sizeof(float));
    entries[0]  = 1.0f;
    entries[5]  = 1.0f;
    entries[10] = 1.0f;
    entries[15] = 1.0f;

    const float angleRad = DEG2RAD(angle);
    entries[0] = cos(angleRad);
    entries[2] = -sin(angleRad);
    entries[8] = -entries[2];
    entries[10] = entries[0];

    matrix = glm::make_mat4(entries);

    return matrix;
}

glm::mat4 SetRotationZ(float angle)
{
   // code

   glm::mat4 matrix = glm::mat4(1.0f);

   float entries[16];

   // Load Identity
    
   memset(entries, 0, 16*sizeof(float));
   entries[0]  = 1.0f;
   entries[5]  = 1.0f;
   entries[10] = 1.0f;
   entries[15] = 1.0f;

   const float angleRad = DEG2RAD(angle);
   entries[0] = cos(angleRad);
   entries[1] = sin(angleRad);
   entries[4] = -entries[1];
   entries[5] = entries[0];

   matrix = glm::make_mat4(entries);

   return matrix;
}

void ClampV2(glm::vec3 &t, glm::vec3 &mins, glm::vec3 &maxes)
{
   CLAMP(t.x, mins.x, maxes.x);
   CLAMP(t.y, mins.y, maxes.y);
   CLAMP(t.z, mins.z, maxes.z);
}

void CalculateLightArea(pLight *light)
{
    // code

   light->lightArea = 0.0f;

   // calculate bounding box of light sphere in view-space
   glm::vec3 centerVS = mCamera->getViewMatrix()*glm::vec4(light->mWorldPosition, 1.0f); // w = 1.0f
    
    // debug
    /*fprintf(gpFile,"\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "Center VS\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "Center VS - %f\n", centerVS.x);
    fprintf(gpFile, "Center VS - %f\n", centerVS.y);
    fprintf(gpFile, "Center VS - %f\n", centerVS.z);
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "\n");
    fprintf(gpFile, "\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "View Matrix.\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    coutMatrixglm(mCamera->getViewMatrix());
    fprintf(gpFile,"\n");*/

   glm::vec3 corners[8];
   corners[0] = centerVS+glm::vec3(-light->radius,    light->radius,   light->radius);
   corners[1] = centerVS+glm::vec3(-light->radius,   -light->radius,   light->radius);
   corners[2] = centerVS+glm::vec3( light->radius,   -light->radius,   light->radius);
   corners[3] = centerVS+glm::vec3( light->radius,    light->radius,   light->radius);
   corners[4] = centerVS+glm::vec3(-light->radius,    light->radius,  -light->radius);
   corners[5] = centerVS+glm::vec3(-light->radius,   -light->radius,  -light->radius);
   corners[6] = centerVS+glm::vec3( light->radius,   -light->radius,  -light->radius);
   corners[7] = centerVS+glm::vec3( light->radius,    light->radius,  -light->radius);

    /*fprintf(gpFile,"\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "corner\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "%d\n", 0);
    fprintf(gpFile, "corner - %f\n", corners[0].x);
    fprintf(gpFile, "corner - %f\n", corners[0].y);
    fprintf(gpFile, "corner - %f\n", corners[0].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 1);
    fprintf(gpFile, "corner - %f\n", corners[1].x);
    fprintf(gpFile, "corner - %f\n", corners[1].y);
    fprintf(gpFile, "corner - %f\n", corners[1].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 2);
    fprintf(gpFile, "corner - %f\n", corners[2].x);
    fprintf(gpFile, "corner - %f\n", corners[2].y);
    fprintf(gpFile, "corner - %f\n", corners[2].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 3);
    fprintf(gpFile, "corner - %f\n", corners[3].x);
    fprintf(gpFile, "corner - %f\n", corners[3].y);
    fprintf(gpFile, "corner - %f\n", corners[3].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 4);
    fprintf(gpFile, "corner - %f\n", corners[4].x);
    fprintf(gpFile, "corner - %f\n", corners[4].y);
    fprintf(gpFile, "corner - %f\n", corners[4].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 5);
    fprintf(gpFile, "corner - %f\n", corners[5].x);
    fprintf(gpFile, "corner - %f\n", corners[5].y);
    fprintf(gpFile, "corner - %f\n", corners[5].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 6);
    fprintf(gpFile, "corner - %f\n", corners[6].x);
    fprintf(gpFile, "corner - %f\n", corners[6].y);
    fprintf(gpFile, "corner - %f\n", corners[6].z);
    fprintf(gpFile, "\n");
    fprintf(gpFile, "%d\n", 7);
    fprintf(gpFile, "corner - %f\n", corners[7].x);
    fprintf(gpFile, "corner - %f\n", corners[7].y);
    fprintf(gpFile, "corner - %f\n", corners[7].z);
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile,"\n");*/

   // calculate bounding box in clip-space
   Aabb boundingBox;
   boundingBox.Clear();
   for(unsigned int i=0; i<8; i++)
   {
      if(corners[i].z > 0.0f)
         corners[i].z = 0.0f;
      corners[i] = mCamera->getProjectionMatrixV2()*glm::vec4(corners[i], 1.0f);
      corners[i] = (corners[i]*0.5f)+glm::vec3(0.5f, 0.5f, 0.5f);
      boundingBox.Inflate(corners[i]);
   }

    // debug

    /*fprintf(gpFile,"\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "bounding box\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "maxes  - %f\n", boundingBox.maxes.x);
    fprintf(gpFile, "mins   - %f\n", boundingBox.mins.x);
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile,"\n");*/
        
   // calculate light area in screen-space
   float width  = (boundingBox.maxes.x-boundingBox.mins.x)*WindowWidth;
   float height = (boundingBox.maxes.y-boundingBox.mins.y)*WindowHeight;
    

   light->lightArea = std::max<float>(width, height);

    // debug
    /*fprintf(gpFile,"\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "light area\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "light area - %f\n", light->lightArea);
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile,"\n");*/

   // clip bounding box 
   ClampV2(boundingBox.mins,  glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f));
   ClampV2(boundingBox.maxes, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 1.0f, 1.0f));
   
    // debug
    /*fprintf(gpFile,"\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "bounding box\n");
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile, "maxes  - %f\n", boundingBox.maxes.x);
    fprintf(gpFile, "mins   - %f\n", boundingBox.mins.x);
    fprintf(gpFile, "-----------------------------------------------------\n");
    fprintf(gpFile,"\n");*/
}

void updatePointLightShadowMatrix(unsigned int index)
{
   // code

   CalculateLightArea(&pointLight[index]);

   TileMapClear();

   // get corresponding tile in tiled shadow map
   Tile tile;

   bool result = TileMapGetTile(pointLight[index].lightArea, tile);

   glm::mat4 shadowTexMatrices[4];
   shadowTexMatrices[0] =  Set(tile.size, 0.0f, 0.0f, 0.0f, 0.0f, tile.size*0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                                tile.position.x, tile.position.y-(tile.size*0.5f), 0.0f, 1.0f);
   shadowTexMatrices[1] =  Set(tile.size*0.5f, 0.0f, 0.0f, 0.0f, 0.0f, tile.size, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                                tile.position.x+(tile.size*0.5f), tile.position.y, 0.0f, 1.0f);
   shadowTexMatrices[2] =  Set(tile.size, 0.0f, 0.0f, 0.0f, 0.0f, tile.size*0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                                tile.position.x, tile.position.y+(tile.size*0.5f), 0.0f, 1.0f);
   shadowTexMatrices[3] =  Set(tile.size*0.5f, 0.0f, 0.0f, 0.0f, 0.0f, tile.size, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 
                                tile.position.x-(tile.size*0.5f), tile.position.y, 0.0f, 1.0f);

   glm::mat4 shadowTransMatrix, shadowViewMatrix;
   shadowTransMatrix = glm::translate(glm::mat4(1.0), (-pointLight[index].mWorldPosition));
    
   // debug
   /*fprintf(gpFile, "\n");
   fprintf(gpFile, "-----------------------------------------------------\n");
   fprintf(gpFile, "Shadow View Projection Matrix.\n");
   fprintf(gpFile, "-----------------------------------------------------\n");*/
    
   for (unsigned int i=0; i<4; i++)
   {
      shadowViewMatrix = pointLight[index].tiledShadowRotMatrices[i]*shadowTransMatrix;
      unsigned int j = i & 1;
      pointLight[index].shadowViewProjMatrices[i] = shadowTexMatrices[i]*pointLight[index].mProjectionMatrix[j]*shadowViewMatrix;

      //coutMatrixglm(pointLight[index].shadowViewProjMatrices[i]);
   }

   //fprintf(gpFile, "-----------------------------------------------------\n");
   //fprintf(gpFile, "\n");
}

void updatePointLightProjMatrix(GLint index)
{
   // code

   const float fov0 = 143.98570868f+1.99273682f;
   const float fov1 = 125.26438968f+2.78596497f;

   pointLight[index].mProjectionMatrix[0] = SetPerspective(glm::vec2(fov0, fov1), 0.2f, pointLight[index].radius);
   pointLight[index].mProjectionMatrix[1] = SetPerspective(glm::vec2(fov1, fov0), 0.2f, pointLight[index].radius);

   glm::mat4 xRotMatrix, yRotMatrix, zRotMatrix;
   xRotMatrix = SetRotationY(180.0f);
   yRotMatrix = SetRotationX(27.36780516f);
   pointLight[index].tiledShadowRotMatrices[0] = yRotMatrix*xRotMatrix;
   xRotMatrix = SetRotationY(0.0f);
   yRotMatrix = SetRotationX(27.36780516f);
   zRotMatrix = SetRotationZ(90.0f);
   pointLight[index].tiledShadowRotMatrices[1] = zRotMatrix*yRotMatrix*xRotMatrix;
   xRotMatrix = SetRotationY(270.0f);
   yRotMatrix = SetRotationX(-27.36780516f);
   pointLight[index].tiledShadowRotMatrices[2] = yRotMatrix*xRotMatrix; 
   xRotMatrix = SetRotationY(90.0f);
   yRotMatrix = SetRotationX(-27.36780516f);
   zRotMatrix = SetRotationZ(90.0f);
   pointLight[index].tiledShadowRotMatrices[3] = zRotMatrix*yRotMatrix*xRotMatrix;

   pointLight[index].invShadowMapSize.x = 1.0f/(float)POINT_SHADOWMAP_RESOLUTION;
   pointLight[index].invShadowMapSize.y = 1.0f/(float)POINT_SHADOWMAP_RESOLUTION;

   // debug
   /*
   fprintf(gpFile, "\n");
   fprintf(gpFile, "------------------------------------------------\n");
   fprintf(gpFile, "Light Projection Matrix-\n");
   fprintf(gpFile, "------------------------------------------------\n");
   coutMatrixglm(pointLight[index].mProjectionMatrix[0]);
   fprintf(gpFile, "------------------------------------------------\n");
   fprintf(gpFile, "------------------------------------------------\n");
   coutMatrixglm(pointLight[index].mProjectionMatrix[1]);
   fprintf(gpFile, "------------------------------------------------\n");
   fprintf(gpFile, "\n");
   */
}


void updatePointLightViewMatrix(GLint index)
{
   glm::mat4 rotationMatrix;
   rotationMatrix                               = glm::rotate(glm::mat4(1.0), -pointLight[index].mAngleZ_pLight, WORLD_ZAXIS);
   rotationMatrix                               = glm::rotate(rotationMatrix, -pointLight[index].mAngleY_pLight, WORLD_YAXIS);
   rotationMatrix                               = glm::rotate(rotationMatrix, -pointLight[index].mAngleX_pLight, WORLD_XAXIS);

   pointLight[index].m_local_xAxis_pLight       = rotationMatrix * glm::vec4(WORLD_XAXIS, 0.0f);
   pointLight[index].m_local_yAxis_pLight       = rotationMatrix * glm::vec4(WORLD_YAXIS, 0.0f);
   pointLight[index].m_local_zAxis_pLight       = rotationMatrix * glm::vec4(WORLD_ZAXIS, 0.0f);

   pointLight[index].mViewMatrix                = glm::lookAt(pointLight[index].mWorldPosition, pointLight[index].mWorldPosition + glm::vec3(-pointLight[index].m_local_zAxis_pLight), glm::vec3(pointLight[index].m_local_yAxis_pLight));

   pointLight[index].mInverseViewMatrix         = glm::inverse(pointLight[index].mViewMatrix);

   // debug
   //fprintf(gpFile, "\n");
   //fprintf(gpFile, "Light View Matrix-\n");
   //coutMatrixglm(pointLight[index].mViewMatrix);
   //fprintf(gpFile, "\n");
   
   // debug
   //fprintf(gpFile, "\n");
   //fprintf(gpFile, "Light Inverse View Matrix-\n");
   //coutMatrixglm(pointLight[index].mInverseViewMatrix);
   //fprintf(gpFile, "\n");
}

void setupPointLightMatrices(glm::vec3 worldPosition,
                              glm::vec3 I,
                              GLfloat constantAttenuation,
                              GLfloat linearAttenuation,
                              GLfloat quadraticAttenuation,
                              GLfloat angleX, GLfloat angleY, GLfloat angleZ,
                              unsigned int radius,
                              GLint index)
{
   pointLight[index].mWorldPosition            = worldPosition;
   pointLight[index].mI                        = I;
   pointLight[index].mConstantAttenuation      = constantAttenuation;
   pointLight[index].mLinearAttenuation        = linearAttenuation;
   pointLight[index].mQuadraticAttenuation     = quadraticAttenuation;
   pointLight[index].mAngleX_pLight            = angleX;
   pointLight[index].mAngleY_pLight            = angleY;
   pointLight[index].mAngleZ_pLight            = angleZ;
   pointLight[index].radius                    = radius;
   
   pointLight[index].zNear = 0.2f;

   // debug
   /*
   fprintf(gpFile, "\n");
   fprintf(gpFile, "Light %d\n", index);
   fprintf(gpFile, "Point Light Attributes...\n");
   fprintf(gpFile, "World Position X\t%f\tY\t%f\tZ\t%f\n",  worldPosition.x, worldPosition.y, worldPosition.z);
   fprintf(gpFile, "I X\t%f\tY\t%f\tZ\t%f\n",               I.x, I.y, I.z);
   fprintf(gpFile, "Constant Attenuation %f\n",             constantAttenuation);
   fprintf(gpFile, "Constant Attenuation %f\n",             quadraticAttenuation);
   fprintf(gpFile, "angle X %f\n",                          angleX);
   fprintf(gpFile, "angle Y %f\n",                          angleY);
   fprintf(gpFile, "angle Z %f\n",                          angleZ);
   fprintf(gpFile, "Light Radius %d\n",                     radius);
   fprintf(gpFile, "\n");
   */

   pointLight[index].mChanged = true;

   // init local light coordinate system
   pointLight[index].m_local_xAxis_pLight = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
   pointLight[index].m_local_yAxis_pLight = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
   pointLight[index].m_local_zAxis_pLight = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

   updatePointLightViewMatrix(index);
   updatePointLightProjMatrix(index);

   updatePointLightShadowMatrix(index);
}

void preparePointLight(PointLightData *point, unsigned int index)
{
   // code

   //debug
   //fprintf(gpFile, "Inside Prepare Point Light.\n");

	setupPointLightMatrices(point->position,
                           point->I,
                           point->constantAttenuation,
                           point->linearAttenuation,
                           point->quadraticAttenuation,
                           point->angleX,
                           point->angleY,
                           point->angleZ,
                           point->radius,
                           index);
}


void updatePointLight(PointLightData *point, unsigned int index)
{
   // code

   pointLight[index].mWorldPosition            = point->position;
   pointLight[index].mI                        = point->I;
   pointLight[index].mConstantAttenuation      = point->constantAttenuation;
   pointLight[index].mLinearAttenuation        = point->linearAttenuation;
   pointLight[index].mQuadraticAttenuation     = point->quadraticAttenuation;
   pointLight[index].mAngleX_pLight            = point->angleX;
   pointLight[index].mAngleY_pLight            = point->angleY;
   pointLight[index].mAngleZ_pLight            = point->angleZ;
   pointLight[index].radius                    = point->radius;

   pointLight[index].m_local_xAxis_pLight = glm::vec4(1.0f, 0.0f, 0.0f, 0.0f);
   pointLight[index].m_local_yAxis_pLight = glm::vec4(0.0f, 1.0f, 0.0f, 0.0f);
   pointLight[index].m_local_zAxis_pLight = glm::vec4(0.0f, 0.0f, 1.0f, 0.0f);

   updatePointLightViewMatrix(index);

   updatePointLightShadowMatrix(index);
}

unsigned int getNumPointLights(void)                                                            { return mNumPointLights; }

glm::mat4& getPointLightViewMatrix(unsigned int index)                                          { return pointLight[index].mViewMatrix; }

glm::mat4& getPointLightInverseViewMatrix(unsigned int index)                                   { return pointLight[index].mInverseViewMatrix; }

glm::vec3& getPointLightI(unsigned int index)                                                   { return pointLight[index].mI; };

float getPointLightConstantAttenuation(unsigned int index)                                      { return pointLight[index].mConstantAttenuation; }

float getPointLightLinearAttenuation(unsigned int index)                                        { return pointLight[index].mLinearAttenuation; }

float getPointLightQuadraticAttenuation(unsigned int index)                                     { return pointLight[index].mQuadraticAttenuation; }

glm::vec3& getPointLightPosition(unsigned int index)                                            { return pointLight[index].mWorldPosition; }

glm::mat4& getPointLightShadowViewProjectionMatrix(unsigned int index, unsigned int face)       { return pointLight[index].shadowViewProjMatrices[face]; }

glm::vec2& getPointLightInvShadowMapSize(unsigned int index)                                    { return pointLight[index].invShadowMapSize; }

unsigned int getPointLightRadius(unsigned int index)                                            { return pointLight[index].radius; }

GLvoid getPointLight(unsigned int index, PointLightData *point)
{
   point->constantAttenuation    = pointLight[index].mConstantAttenuation;
   point->linearAttenuation      = pointLight[index].mLinearAttenuation;
	point->quadraticAttenuation   = pointLight[index].mQuadraticAttenuation;
	point->angleX                 = pointLight[index].mAngleX_pLight;
	point->angleY                 = pointLight[index].mAngleY_pLight;
	point->angleZ                 = pointLight[index].mAngleZ_pLight;

	//Position
	point->position.x             = pointLight[index].mWorldPosition.x;
	point->position.y             = pointLight[index].mWorldPosition.y;
	point->position.z             = pointLight[index].mWorldPosition.z;

	// I
	point->I.x                    = pointLight[index].mI.x;
	point->I.y                    = pointLight[index].mI.y;
	point->I.z                    = pointLight[index].mI.z;

   point->radius                 = pointLight[index].radius;
}

#endif