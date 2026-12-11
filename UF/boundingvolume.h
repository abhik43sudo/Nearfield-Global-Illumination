/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef BVOLUME_H
#define BVOLUME_H

GLfloat         mOriginalAABB[6]; ///< minX, minY, minZ, maxX, maxY, maxZ (after initial model loading)
glm::vec4       mOriginalAABBCorners[8];
glm::mat4       mTransformationMatrix; ///< column-major OpenGL transformation matrix
GLfloat         mCurrentAABB[6]; ///< minX, minY, minZ maxX, maxY, maxZ in world space
GLfloat         mSceneBoundingBox[6]; // bounding box of static parts of the loaded scene in world coordinates
glm::vec3       mSceneBoundingBoxDimension;
glm::vec3       mSceneBoundingBoxCenter;


void drawAABB(int index, GLfloat minX, GLfloat minY, GLfloat minZ,
               GLfloat maxX, GLfloat maxY, GLfloat maxZ)
{
    // fill vertices
    GLfloat vertices[] = {
                            minX,minY,minZ, minX,maxY,minZ, maxX,maxY,minZ, maxX,minY,minZ, // front face
                            minX,minY,maxZ, maxX,minY,maxZ, maxX,maxY,maxZ, minX,maxY,maxZ, // back face
                            minX,minY,minZ, minX,minY,maxZ, minX,maxY,maxZ, minX,maxY,minZ, // left face
                            maxX,minY,minZ, maxX,maxY,minZ, maxX,maxY,maxZ, maxX,minY,maxZ, // right face
                            minX,minY,minZ, maxX,minY,minZ, maxX,minY,maxZ, minX,minY,maxZ, // bottom face  
                            minX,maxY,minZ, minX,maxY,maxZ, maxX,maxY,maxZ, maxX,maxY,minZ  // top face
                          };

    glGenVertexArrays(1, &models[index].vao_aabb);
    glBindVertexArray(models[index].vao_aabb);
    
    // position
    glGenBuffers(1, &models[index].vbo_position_aabb);
    glBindBuffer(GL_ARRAY_BUFFER, models[index].vbo_position_aabb);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

void prepareDrawAABB(GLfloat *box, int index)
{
    // debug
    drawAABB(index, box[0], box[1], box[2], box[3], box[4], box[5]);
}

void computeAABB(int index)
{
    // code

    GLfloat boundingBox[6];

    GLfloat maxX, minX, maxY, minY, maxZ, minZ;

    /* get the max/mins from first vertex */
    maxX = minX = mVertices.at(1)[0]; // x
    maxY = minY = mVertices.at(1)[1]; // y
    maxZ = minZ = mVertices.at(1)[2]; // z
    for (unsigned int i = 1; i < mVertices.size(); i++)
    {
        if (maxX < mVertices.at(i)[0])
            maxX = mVertices.at(i)[0];
        if (minX > mVertices.at(i)[0])
            minX = mVertices.at(i)[0];
        
        if (maxY < mVertices.at(i)[1])
            maxY = mVertices.at(i)[1];
        if (minY > mVertices.at(i)[1])
            minY = mVertices.at(i)[1];

        if (maxZ < mVertices.at(i)[2])
            maxZ = mVertices.at(i)[2];
        if (minZ > mVertices.at(i)[2])
            minZ = mVertices.at(i)[2];
    }

    boundingBox[0] = minX;
    boundingBox[1] = minY;
    boundingBox[2] = minZ;
    boundingBox[3] = maxX;
    boundingBox[4] = maxY;
    boundingBox[5] = maxZ;

    // debug
    fprintf(gpFile, "Bounding Box min X - %f\n", boundingBox[0]);
    fprintf(gpFile, "Bounding Box min Y - %f\n", boundingBox[1]);
    fprintf(gpFile, "Bounding Box min Z - %f\n", boundingBox[2]);
    fprintf(gpFile, "Bounding Box max X - %f\n", boundingBox[3]);
    fprintf(gpFile, "Bounding Box max Y - %f\n", boundingBox[4]);
    fprintf(gpFile, "Bounding Box max Z - %f\n", boundingBox[5]);

    for (int i = 0; i < 6; i++)
    models[index].AABB[i] = boundingBox[i];

    prepareDrawAABB(models[index].AABB, index);
}


/*GLvoid glmCenter()
{
   // debug

   GLfloat bb[6];
   glmBoundingBox(bb);

   GLfloat minX = bb[0];
   GLfloat minY = bb[1];
   GLfloat minZ = bb[2];
   GLfloat maxX = bb[3];
   GLfloat maxY = bb[4];
   GLfloat maxZ = bb[5];

   /* calculate model width, height, and depth */
   /*float w = abs(maxX) + abs(minX);
   float h = abs(maxY) + abs(minY);
   float d = abs(maxZ) + abs(minZ);

   /* calculate center of the model */
   /*float cx = (maxX + minX) / 2.0f;
   float cy = (maxY + minY) / 2.0f;
   float cz = (maxZ + minZ) / 2.0f;

   /* translate around center then scale */
   /*for (unsigned int i = 1; i < mVertices.size(); i++)
   {
      mVertices.at(i)[0] -= cx;
      mVertices.at(i)[1] -= cy;
      mVertices.at(i)[2] -= cz;
   }

   //mCentered = true;
}*/


void computeSceneBoundingBox(void)
{
    GLfloat boundingBox[6];

    mSceneBoundingBox[0] =  std::numeric_limits<float>::max();
    mSceneBoundingBox[1] =  std::numeric_limits<float>::max();
    mSceneBoundingBox[2] =  std::numeric_limits<float>::max();
    mSceneBoundingBox[3] = -std::numeric_limits<float>::max();
    mSceneBoundingBox[4] = -std::numeric_limits<float>::max();
    mSceneBoundingBox[5] = -std::numeric_limits<float>::max();

    
    for (int i = 0; i < MAX_OBJECTS; i++)
    {

        for (int k = 0; k < 6; k++)
        boundingBox[k] = models[i].AABB[k];

        // debug
        /*fprintf(gpFile, "Current AABB - Model %d\n", i);
        fprintf(gpFile, " %f\n", boundingBox[0]);
        fprintf(gpFile, " %f\n", boundingBox[1]);
        fprintf(gpFile, " %f\n", boundingBox[2]);
        fprintf(gpFile, " %f\n", boundingBox[3]);
        fprintf(gpFile, " %f\n", boundingBox[4]);
        fprintf(gpFile, " %f\n", boundingBox[5]);*/

        // get min / max
        for (int j = 0; j < 3; j++)
        {
            // min
            if (mSceneBoundingBox[j] > boundingBox[j])
            mSceneBoundingBox[j] = boundingBox[j];

            // max
            if (mSceneBoundingBox[j+3] < boundingBox[j+3])
            mSceneBoundingBox[j+3] = boundingBox[j+3];
        }
    }
    
    mSceneBoundingBoxDimension[0] = mSceneBoundingBox[3] - mSceneBoundingBox[0]; // x
    mSceneBoundingBoxDimension[1] = mSceneBoundingBox[4] - mSceneBoundingBox[1]; // y
    mSceneBoundingBoxDimension[2] = mSceneBoundingBox[5] - mSceneBoundingBox[2]; // z

    mSceneBoundingBoxCenter[0]    = (mSceneBoundingBox[0] + mSceneBoundingBox[3]) * 0.5f; // x
    mSceneBoundingBoxCenter[1]    = (mSceneBoundingBox[1] + mSceneBoundingBox[4]) * 0.5f; // y
    mSceneBoundingBoxCenter[2]    = (mSceneBoundingBox[2] + mSceneBoundingBox[5]) * 0.5f; // z

    // debug
    /*fprintf(gpFile, "Scene Bounding Box\n");
    fprintf(gpFile, " %f\n", mSceneBoundingBox[0]);
    fprintf(gpFile, " %f\n", mSceneBoundingBox[1]);
    fprintf(gpFile, " %f\n", mSceneBoundingBox[2]);
    fprintf(gpFile, " %f\n", mSceneBoundingBox[3]);
    fprintf(gpFile, " %f\n", mSceneBoundingBox[4]);
    fprintf(gpFile, " %f\n", mSceneBoundingBox[5]);*/

    /*fprintf(gpFile, "Scene BB Dimension X\t%f\n", mSceneBoundingBoxDimension[0]);
    fprintf(gpFile, "Scene BB Dimension Y\t%f\n", mSceneBoundingBoxDimension[1]);
    fprintf(gpFile, "Scene BB Dimension Z\t%f\n", mSceneBoundingBoxDimension[2]);

    fprintf(gpFile, "Scene BB Center X\t%f\n", mSceneBoundingBoxCenter[0]);
    fprintf(gpFile, "Scene BB Center Y\t%f\n", mSceneBoundingBoxCenter[1]);
    fprintf(gpFile, "Scene BB Center Z\t%f\n", mSceneBoundingBoxCenter[2]);*/
}

GLfloat* getSceneBoundingBox(GLvoid)
{
    return mSceneBoundingBox;
}


void getCurrentAABB(GLfloat *boundingBox)
{
    for (int i = 0; i < 6; i++)
    {
        boundingBox[i] = models[0].AABB[i];
    }
}

#endif