/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef VOXELVISUALIZATION_H
#define VOXELVISUALIZATION_H


GLuint *mSliceData      = 0;
int  mCurrentSliceSize  = 0;
bool mFirstSliceRun     = true;
int  mNumVoxels         = 0;

GLuint pInstancedCubes;

GLuint vao_instance;
GLuint vbo_position_instance;
GLuint vbo_color_instance;

GLuint modelMatrixUniform_pInstancedCubes;
GLuint viewMatrixUniform_pInstancedCubes;
GLuint projectionMatrixUniform_pInstancedCubes;
GLuint scaleUniform_pInstancedCubes;
GLuint tbotranslateUniform_pInstancedCubes;

// for instanced cube rendering
GLuint tboTranslate;
GLuint vboTranslate;

GLfloat gAngle = 0.0f;

GLuint vao_sbbox;
GLuint vbo_position_sbbox;

GLint createVoxelVisualizerShaderProgram(void)
{
    
    GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

    // vertex shader
    GLuint vs = LoadShaders("./media/shaders/InstancedCubes.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    // Fragment shader
    GLuint fs = LoadShaders("./media/shaders/InstancedCubes.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program

    pInstancedCubes = glCreateProgram();

    glAttachShader(pInstancedCubes, vs);
    glAttachShader(pInstancedCubes, fs);

    glBindAttribLocation(pInstancedCubes, AMC_ATTRIBUTE_POSITION, "vPosition");
    glBindAttribLocation(pInstancedCubes, AMC_ATTRIBUTE_COLORS,   "vColor");

    glLinkProgram(pInstancedCubes);
    glGetProgramiv(pInstancedCubes, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pInstancedCubes, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pInstancedCubes, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }
    }

    glDetachShader(pInstancedCubes, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pInstancedCubes, fs);
    glDeleteShader(fs);
    fs = 0;

    modelMatrixUniform_pInstancedCubes      = glGetUniformLocation(pInstancedCubes, "modelMatrix");
    viewMatrixUniform_pInstancedCubes       = glGetUniformLocation(pInstancedCubes, "viewMatrix");
    projectionMatrixUniform_pInstancedCubes = glGetUniformLocation(pInstancedCubes, "projectionMatrix");

    scaleUniform_pInstancedCubes            = glGetUniformLocation(pInstancedCubes, "scale");
    tbotranslateUniform_pInstancedCubes     = glGetUniformLocation(pInstancedCubes, "tboTranslate");

    return 0;
}

GLvoid drawBox(GLfloat minX, GLfloat minY, GLfloat minZ,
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

    glGenVertexArrays(1, &vao_sbbox);
    glBindVertexArray(vao_sbbox);
    
    // position
    glGenBuffers(1, &vbo_position_sbbox);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_position_sbbox);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
}

GLvoid prepareDrawBox(GLfloat box[6])
{
    // debug
    /*fprintf(gpFile, "Scene Boudning Box %f\n", box[0]);
    fprintf(gpFile, "Scene Boudning Box %f\n", box[1]);
    fprintf(gpFile, "Scene Boudning Box %f\n", box[2]);
    fprintf(gpFile, "Scene Boudning Box %f\n", box[3]);
    fprintf(gpFile, "Scene Boudning Box %f\n", box[4]);
    fprintf(gpFile, "Scene Boudning Box %f\n", box[5]);*/

    drawBox(box[0], box[1], box[2], box[3], box[4], box[5]);
}

void createVoxelBuffers(void)
{
    // vertex coords array
    GLfloat vertices[] = {  1,1,1,  0,1,1,  0,0,1,  1,0,1,      // v0-v1-v2-v3
                            1,1,1,  1,0,1,  1,0,0,  1,1,0,      // v0-v3-v4-v5
                            1,1,1,  1,1,0,  0,1,0,  0,1,1,      // v0-v5-v6-v1
                            0,1,1,  0,1,0,  0,0,0,  0,0,1,      // v1-v6-v7-v2
                            0,0,0,  1,0,0,  1,0,1,  0,0,1,      // v7-v4-v3-v2
                            1,0,0,  0,0,0,  0,1,0,  1,1,0       // v4-v7-v6-v5
                         };                                     

    // normal array
    GLfloat normals[] = {   0,0,1,    0,0,1,   0,0,1,   0,0,1,   // v0-v1-v2-v3
                            1,0,0,    1,0,0,   1,0,0,   1,0,0,   // v0-v3-v4-v5
                            0,1,0,    0,1,0,   0,1,0,   0,1,0,   // v0-v5-v6-v1
                           -1,0,0,   -1,0,0,  -1,0,0,  -1,0,0,   // v1-v6-v7-v2
                            0,-1,0,   0,-1,0,  0,-1,0,  0,-1,0,  // v7-v4-v3-v2
                            0,0,-1,   0,0,-1,  0,0,-1,  0,0,-1   // v4-v7-v6-v5   
                        };        

    // grey shades
    GLfloat colors[]  = {
                            1,1,1,  0.9f,0.9f,0.9f,  0.7f,0.7f,0.7f,  0.8f,0.8f,0.8f,              // v0-v1-v2-v3
                            1,1,1,  0.8f,0.8f,0.8f,  0.7f,0.7f,0.7f,  0.8f,0.8f,0.8f,              // v0-v3-v4-v5
                            1,1,1,  0.9f,0.9f,0.9f,  0.7f,0.7f,0.7f,  0.9f,0.9f,0.9f,              // v0-v5-v6-v1
                            0.9f,0.9f,0.9f,  0.7f,0.7f,0.7f,  0.15,0.15,0.15,  0.7f,0.7f,0.7f,     // v1-v6-v7-v2
                            0.15,0.15,0.15,  0.7f,0.7f,0.7f,  0.8f,0.8f,0.8f,  0.7f,0.7f,0.7f,     // v7-v4-v3-v2
                            0.7f,0.7f,0.7f,  0.15,0.15,0.15,  0.7f,0.7f,0.7f,  0.9f,0.9f,0.9f      // v4-v7-v6-v5         
                        };

    glGenTextures(1, &tboTranslate);
    glGenBuffers(1, &vboTranslate);
   
    glGenVertexArrays(1, &vao_instance);
    glBindVertexArray(vao_instance);
    // position
    glGenBuffers(1, &vbo_position_instance);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_position_instance);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    // color
    glGenBuffers(1, &vbo_color_instance);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_color_instance);
    glBufferData(GL_ARRAY_BUFFER, sizeof(colors), colors, GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_COLORS, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_COLORS);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindVertexArray(0);

    // buffers for bounding box
    prepareDrawBox(getSceneBoundingBox());
}

GLint PrepareVoxelVisualizationPipeline(void)
{
    // shader program
    if (createVoxelVisualizerShaderProgram() < 0)
	{
		// debug
		fprintf(gpFile, "Creating Voxel Shader Failed.Exitting Now...\n");
		return -1;	
	}

    // buffers
    createVoxelBuffers();

    // fbo

    return 0;
}


void drawVoxelsAsCubesInstanced(void)
{
    // debug
    //fprintf(gpFile, "Entering drawVoxelsAsCubesInstanced()\n");
    //fprintf(gpFile, "\tVoxel Texture Resolution : %d %d\n", mVoxelTextureResX, resY);

    if(mSliceData == 0)
    {
        mSliceData = new GLuint[mVoxelTextureResX * mVoxelTextureResY * 4];
        mCurrentSliceSize = mVoxelTextureResX * mVoxelTextureResY * 4;
    }
    else if(mCurrentSliceSize < int(mVoxelTextureResX * mVoxelTextureResY * 4))
    {
        delete[] mSliceData;
        mSliceData = new GLuint[mVoxelTextureResX * mVoxelTextureResY * 4];
        mCurrentSliceSize = mVoxelTextureResX * mVoxelTextureResY * 4;
    }


    //Frustum f = voxelCameraFrustum();
    Frustum f = getFrustum();

    float voxelWidth  = f.width  / mVoxelTextureResX;
    float voxelHeight = f.height / mVoxelTextureResY;
    float voxelLength = f.zRange / 128;

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Voxel Width  %f\n", voxelWidth);
    fprintf(gpFile, "Voxel Height %f\n", voxelHeight);
    fprintf(gpFile, "Voxel Length %f\n", voxelLength);
    fprintf(gpFile, "\n");*/

    if(mFirstSliceRun)
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, getVoxelTexture());
        glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, mSliceData);
        glBindTexture(GL_TEXTURE_2D, 0);

        int bitsPerChannel = 32;
        GLuint mask = GLuint(pow(2.0, double(bitsPerChannel-1)));

        GLuint val;
        mNumVoxels = 0;
        std::vector<float> translate;

        // COLLECT DATA

        for (unsigned int y = 0; y < mVoxelTextureResY; y++)
        {
            for(unsigned int x = 0; x < mVoxelTextureResX; x++)
            {
                for (int channel = 0; channel < 4; channel++)
                {
                int pos = 4 * mVoxelTextureResX * y + 4 * x + channel;
                val = mSliceData[pos];

                mask = GLuint(pow(2.0, double(bitsPerChannel-1)));
                for (int b = 0; b < bitsPerChannel; b++)
                {
                    int z = channel * bitsPerChannel + b;
                    if (val & mask)
                    {
                        mNumVoxels++;
                        translate.push_back(f.left + x * voxelWidth);
                        translate.push_back(f.bottom + y * voxelHeight);
                        translate.push_back(-f.zNear - (z + 1) * voxelLength);
                        translate.push_back(0);
                    }
                    mask = mask >> 1;
                }

                }//end for channel
            }// end for x 

        }// end for y

        unsigned int data_size = mNumVoxels*4*sizeof(float);
        glBindBuffer(GL_ARRAY_BUFFER, vboTranslate);
        glBufferData(GL_ARRAY_BUFFER, data_size, &translate[0], GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // debug
    //fprintf(gpFile, "\n");
    //fprintf(gpFile, "Num  Voxels %d\n", mNumVoxels);
    //fprintf(gpFile, "\n");

    glUseProgram(pInstancedCubes);

    glUniform1i(tbotranslateUniform_pInstancedCubes, 0);
    glUniform3f(scaleUniform_pInstancedCubes, voxelWidth, voxelHeight, voxelLength);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_BUFFER, tboTranslate);
    glTexBuffer(GL_TEXTURE_BUFFER, GL_RGBA32F, vboTranslate);

    // RENDER 

    glEnable(GL_CULL_FACE);
    glLineWidth(2.0);

	mat4 modelMatrix 		= mat4::identity();
	mat4 viewMatrix  		= mat4::identity();
	mat4 translationMatrix 	= mat4::identity();

	translationMatrix 	    = translate(0.0f, 0.0f, -7.0f);
	modelMatrix 		    = translationMatrix;
    //modelMatrix             = modelMatrix * rotate(gAngle, 0.0f, 1.0f, 0.0f);

	glUniformMatrix4fv(modelMatrixUniform_pInstancedCubes, 		 	1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform_pInstancedCubes,  		 	1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform_pInstancedCubes , 	1, GL_FALSE, PerspectiveProjectionMatrix);

    // PP
    glBindVertexArray(vao_instance);
    glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 24, mNumVoxels);
    glBindVertexArray(0);

    glBindVertexArray(vao_instance);
    glDrawArraysInstanced(GL_LINES, 0, 24, mNumVoxels);
    glBindVertexArray(0);

    glDisable(GL_CULL_FACE);

    glDisableClientState(GL_VERTEX_ARRAY);  // disable vertex arrays
    glDisableClientState(GL_NORMAL_ARRAY);

    // db
    //fprintf(gpFile, "Drawing %d voxels", mNumVoxels);
    //double density = mNumVoxels / (mVoxelTextureResX * resY * 128.0);
    //cout <<  "Data density: " << density * 100 << " % " << "\r"<< endl;

   //delete[] mSliceData;*/

    // debug
    //fprintf(gpFile, "Exitting drawVoxelsAsCubesInstanced()\n");

    //gAngle += 0.5f;
    //if (gAngle >= 360.0f)
        //gAngle = 0.0f;
}

GLvoid drawVoxelsAsCubesInstancedMipmapped(GLint level)
{
    GLuint level0_resX = mVoxelTextureResX;
    GLuint level0_resY = mVoxelTextureResY;

    GLint maxMipMapLevel = computeMaxLevel(level0_resX);

    GLint currentMipmapLevel = level;
    GLint thisLevelResX = level0_resX / pow(2.0, currentMipmapLevel);
    GLint thisLevelResY = level0_resY / pow(2.0, currentMipmapLevel);

    if(mSliceData == 0)
    {
        mSliceData = new GLuint[thisLevelResX * thisLevelResY * sizeof(GLuint)];
        mCurrentSliceSize = thisLevelResX * thisLevelResY * sizeof(GLuint);
    }
    else if(mCurrentSliceSize != GLint(thisLevelResX * thisLevelResY * sizeof(GLuint)))
    {
        delete[] mSliceData;
        mSliceData = new GLuint[thisLevelResX * thisLevelResY * sizeof(GLuint)];
        mCurrentSliceSize = thisLevelResX * thisLevelResY * sizeof(GLuint);
    }


    //Frustum f = voxelCameraFrustum();
    Frustum f = getFrustum();

    float voxelWidth  = f.width  / thisLevelResX;
    float voxelHeight = f.height / thisLevelResY;
    float voxelLength = f.zRange / 128;

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Voxel Width  %f\n", voxelWidth);
    fprintf(gpFile, "Voxel Height %f\n", voxelHeight);
    fprintf(gpFile, "Voxel Length %f\n", voxelLength);
    fprintf(gpFile, "\n");*/

    if(mFirstSliceRun)
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, getVoxelTexture());
        glGetTexImage(GL_TEXTURE_2D, currentMipmapLevel, GL_RGBA_INTEGER, GL_UNSIGNED_INT, mSliceData);
        glBindTexture(GL_TEXTURE_2D, 0);

        int bitsPerChannel = 32;
        GLuint mask = GLuint(pow(2.0, double(bitsPerChannel-1)));

        GLuint val;
        mNumVoxels = 0;
        std::vector<float> translate;

        // COLLECT DATA

        for (unsigned int y = 0; y < thisLevelResY; y++)
        {
            for(unsigned int x = 0; x < thisLevelResX; x++)
            {
                for (int channel = 0; channel < 4; channel++)
                {
                int pos = 4 * thisLevelResX * y + 4 * x + channel;
                val = mSliceData[pos];

                mask = GLuint(pow(2.0, double(bitsPerChannel-1)));
                for (int b = 0; b < bitsPerChannel; b++)
                {
                    int z = channel * bitsPerChannel + b;
                    if (val & mask)
                    {
                        mNumVoxels++;
                        translate.push_back(f.left + x * voxelWidth);
                        translate.push_back(f.bottom + y * voxelHeight);
                        translate.push_back(-f.zNear - (z + 1) * voxelLength);
                        translate.push_back(0);
                    }
                    mask = mask >> 1;
                }

                }//end for channel
            }// end for x 

        }// end for y

        unsigned int data_size = mNumVoxels*4*sizeof(float);
        glBindBuffer(GL_ARRAY_BUFFER, vboTranslate);
        glBufferData(GL_ARRAY_BUFFER, data_size, &translate[0], GL_STATIC_DRAW);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Num  Voxels %d\n", mNumVoxels);
    fprintf(gpFile, "\n");*/

    glUseProgram(pInstancedCubes);

    glUniform1i(tbotranslateUniform_pInstancedCubes, 0);
    glUniform3f(scaleUniform_pInstancedCubes, voxelWidth, voxelHeight, voxelLength);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_BUFFER, tboTranslate);
    glTexBuffer(GL_TEXTURE_BUFFER, GL_RGBA32F, vboTranslate);

    // RENDER 

    glEnable(GL_CULL_FACE);
    glLineWidth(2.0);

	mat4 modelMatrix 		= mat4::identity();
	mat4 viewMatrix  		= mat4::identity();
	mat4 translationMatrix 	= mat4::identity();

	translationMatrix 	    = translate(0.0f, 0.0f, -7.0f);
	modelMatrix 		    = translationMatrix;
    //modelMatrix             = modelMatrix * rotate(gAngle, 0.0f, 1.0f, 0.0f);

	glUniformMatrix4fv(modelMatrixUniform_pInstancedCubes, 		 	1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform_pInstancedCubes,  		 	1, GL_FALSE, viewMatrix);
	glUniformMatrix4fv(projectionMatrixUniform_pInstancedCubes , 	1, GL_FALSE, PerspectiveProjectionMatrix);

    // PP
    glBindVertexArray(vao_instance);
    glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 24, mNumVoxels);
    glBindVertexArray(0);

    glBindVertexArray(vao_instance);
    glDrawArraysInstanced(GL_LINES, 0, 24, mNumVoxels);
    glBindVertexArray(0);

    glDisable(GL_CULL_FACE);

    glDisableClientState(GL_VERTEX_ARRAY);  // disable vertex arrays
    glDisableClientState(GL_NORMAL_ARRAY);

    // db
    //fprintf(gpFile, "Drawing %d voxels", mNumVoxels);
    //double density = mNumVoxels / (mVoxelTextureResX * resY * 128.0);
    //cout <<  "Data density: " << density * 100 << " % " << "\r"<< endl;

   //delete[] mSliceData;*/

    // debug
    //fprintf(gpFile, "Exitting drawVoxelsAsCubesInstanced()\n");

    //gAngle += 0.5f;
    //if (gAngle >= 360.0f)
        //gAngle = 0.0f;
}

void deleteVoxelVisualizer(void)
{
    if (vao_instance)
    {
        glDeleteVertexArrays(1, &vao_instance);
        vao_instance = 0;
    }

    if (vbo_position_instance)
    {
        glDeleteBuffers(1, &vbo_position_instance);
        vbo_position_instance = 0;
    }

    if (vbo_color_instance)
    {
        glDeleteBuffers(1, &vbo_color_instance);
        vbo_color_instance = 0;
    }

    if (vao_sbbox)
    {
        glDeleteVertexArrays(1, &vao_sbbox);
        vao_sbbox = 0;
    }

    if (vbo_position_sbbox)
    {
        glDeleteBuffers(1, &vbo_position_sbbox);
        vbo_position_sbbox = 0;
    }

    if (pInstancedCubes)
    {
        GLsizei ShaderCount;
        GLsizei ShaderNumber;

        glUseProgram(pInstancedCubes);

        // ask pInstancedCubes how many shaders are attached to you
        glGetProgramiv(pInstancedCubes, GL_ATTACHED_SHADERS, &ShaderCount);
        GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
        if (pShader)
        {
            // give me attached shaders
            glGetAttachedShaders(pInstancedCubes, ShaderCount, &ShaderCount, pShader);
            for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
            {
                // Detach Shader
                glDetachShader(pInstancedCubes, pShader[ShaderNumber]);
                glDeleteShader(pShader[ShaderNumber]);
                pShader[ShaderNumber] = 0;
            } // end loop

            free(pShader);
        } // end if

        glDeleteProgram(pInstancedCubes);
        pInstancedCubes = 0;
        glUseProgram(0);
    } // end if
}

#endif