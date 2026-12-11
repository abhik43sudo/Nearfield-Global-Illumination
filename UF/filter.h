/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef FILTER_H
#define FILTER_H

GLuint pSpatialUpsampling;

GLuint filterDirectionUniform_pSpatialUpsampling;
GLuint positionBufferUniform_pSpatialUpsampling;
GLuint normalBufferUniform_pSpatialUpsampling;
GLuint inputTexUniform_pSpatialUpsampling;
GLuint materialBufferLowResUniform_pSpatialUpsampling;
GLuint materialBufferHighResUniform_pSpatialUpsampling;
GLuint lowResDiagUniform_pSpatialUpsampling;
GLuint filterRadiusUniform_pSpatialUpsampling;
GLuint distanceLimit_sqrUniform_pSpatialUpsampling;
GLuint normalLimit_sqrUniform_pSpatialUpsampling;
GLuint materialLimitUniform_pSpatialUpsampling;

GLuint fboFilter;
GLuint mTexFilteredX;  ///< filtered in X direction
GLuint mTexFilteredXY; ///< filtered in X and Y direction

GLuint pSurfaceDetail;

GLuint positionBufferUniform_pSurfaceDetail;
GLuint normalBufferUniform_pSurfaceDetail;
GLuint inputTexUniform_pSurfaceDetail;
GLuint cameraPosWorldSpaceUniform_pSurfaceDetail;
GLuint alphaUniform_pSurfaceDetail;

GLint CreateFiletShaderPrograms(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/Screen-Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/SpatialUpsampling.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpatialUpsampling = glCreateProgram();

	glAttachShader(pSpatialUpsampling, vs);
	glAttachShader(pSpatialUpsampling, fs);

	glBindAttribLocation(pSpatialUpsampling, AMC_ATTRIBUTE_POSITION,    "vPosition");
	glBindAttribLocation(pSpatialUpsampling, AMC_ATTRIBUTE_TEXCOORD0, 	"vTexcoord");

	glLinkProgram(pSpatialUpsampling);
	glGetProgramiv(pSpatialUpsampling, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpatialUpsampling, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpatialUpsampling, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Spatial Upsampling Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpatialUpsampling, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpatialUpsampling, fs);
	glDeleteShader(fs);
	fs = 0;

    filterDirectionUniform_pSpatialUpsampling   = glGetUniformLocation(pSpatialUpsampling, "filterDirection");
    positionBufferUniform_pSpatialUpsampling    = glGetUniformLocation(pSpatialUpsampling, "positionBuffer");
    normalBufferUniform_pSpatialUpsampling      = glGetUniformLocation(pSpatialUpsampling, "normalBuffer");
    inputTexUniform_pSpatialUpsampling          = glGetUniformLocation(pSpatialUpsampling, "inputTex");
    materialBufferLowResUniform_pSpatialUpsampling      = glGetUniformLocation(pSpatialUpsampling, "materialBufferLowRes");
    materialBufferHighResUniform_pSpatialUpsampling     = glGetUniformLocation(pSpatialUpsampling, "materialBufferHighRes");
    lowResDiagUniform_pSpatialUpsampling        = glGetUniformLocation(pSpatialUpsampling, "lowResDiag");
    filterRadiusUniform_pSpatialUpsampling      = glGetUniformLocation(pSpatialUpsampling, "filterRadius");
    distanceLimit_sqrUniform_pSpatialUpsampling = glGetUniformLocation(pSpatialUpsampling, "distanceLimit_sqr");
    normalLimit_sqrUniform_pSpatialUpsampling   = glGetUniformLocation(pSpatialUpsampling, "normalLimit_sqr");
    materialLimitUniform_pSpatialUpsampling     = glGetUniformLocation(pSpatialUpsampling, "materialLimit");
    

    // SURFACE DETAIL

	iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/Screen-Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/AddSurfaceDetail.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSurfaceDetail = glCreateProgram();

	glAttachShader(pSurfaceDetail, vs);
	glAttachShader(pSurfaceDetail, fs);

	glBindAttribLocation(pSurfaceDetail, AMC_ATTRIBUTE_POSITION,    "vPosition");
	glBindAttribLocation(pSurfaceDetail, AMC_ATTRIBUTE_TEXCOORD0, 	"vTexcoord");

	glLinkProgram(pSurfaceDetail);
	glGetProgramiv(pSurfaceDetail, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSurfaceDetail, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSurfaceDetail, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create SUrface Detail Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSurfaceDetail, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSurfaceDetail, fs);
	glDeleteShader(fs);
	fs = 0;

    positionBufferUniform_pSurfaceDetail        = glGetUniformLocation(pSurfaceDetail, "positionBuffer");
    normalBufferUniform_pSurfaceDetail          = glGetUniformLocation(pSurfaceDetail, "normalBuffer");
    inputTexUniform_pSurfaceDetail              = glGetUniformLocation(pSurfaceDetail, "inputTex");
    cameraPosWorldSpaceUniform_pSurfaceDetail   = glGetUniformLocation(pSurfaceDetail, "cameraPosWorldSpace");
    alphaUniform_pSurfaceDetail                 = glGetUniformLocation(pSurfaceDetail, "alpha");

    return 0;
}

GLvoid createFilterFBO(GLint width, GLint height)
{   
    // delete existing textures

    if (glIsTexture(mTexFilteredX))
        glDeleteTextures(1, &mTexFilteredX);
    if (glIsTexture(mTexFilteredXY))
        glDeleteTextures(1, &mTexFilteredXY);
    
    // detach textures from fbo

    if (fboFilter)
    {   
        glBindFramebuffer(GL_FRAMEBUFFER, fboFilter);
        
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
    }

    // create empty textures
    mTexFilteredX  = createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR);
    mTexFilteredXY = createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR);

    glGenFramebuffers(1, &fboFilter);
    glBindFramebuffer(GL_FRAMEBUFFER, fboFilter);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mTexFilteredX, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mTexFilteredXY, 0);

    glDrawBuffers(2, buffers01);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);

    // debug
    //fprintf(gpFile, "  <>   [FBO Status] Filter: %s\n", checkFramebufferStatus().c_str());

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


   // Filter
GLint   mFilterRadius;
GLfloat mFilterDistanceLimit;
GLfloat mFilterNormalLimit;
GLfloat mFilterMaterialLimit;
GLint   mFilterIterationRadius;
GLint   mFilterIterations;
GLfloat mSurfaceDetailAlpha;

GLint PrepareFilterPipeline(GLvoid)
{   
    int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

    mFilterRadius           = 9;
    mFilterDistanceLimit    = 0.8f;
    mFilterNormalLimit      = 10.0f;
    mFilterMaterialLimit    = 0.1f;
    mFilterIterationRadius  = 4;
    mFilterIterations       = 2;
    mSurfaceDetailAlpha     = 0.6;

    // create program
    if (CreateFiletShaderPrograms() < 0)
    {
        fprintf(gpFile, "Create Filet Shader Programs Failed. Exitting Now...\n");
		return -1; 
    }

    // create buffers

    // create fbo
    createFilterFBO(mWindowWidth, mWindowHeight);

    return 0;
}


GLvoid upsampleSpatial(GLuint inputTex, int inputWidth, int inputHeight)
{
	glBindFramebuffer(GL_FRAMEBUFFER, fboFilter);

    // X Pass
    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    // full resolution
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, getBuffer(POSITION));
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // full resolution
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, getBuffer(NORMAL));
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // low resolution or same as current
	glActiveTexture(GL_TEXTURE3);
    glBindTexture(GL_TEXTURE_2D, getBuffer(MATERIAL, getCurrentILBufferSize()));  // Need to have current buffer resolution's material SCENE->getBuffer(MATERIAL, SETTINGS->getCurrentILBufferSize()
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // full resolution
    glActiveTexture(GL_TEXTURE4);
    glBindTexture(GL_TEXTURE_2D, getBuffer(MATERIAL));
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, inputTex);
	glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER, GL_LINEAR);


    glUseProgram(pSpatialUpsampling);

    glUniform1i(positionBufferUniform_pSpatialUpsampling,           0); 
    glUniform1i(normalBufferUniform_pSpatialUpsampling,             1);
    glUniform1i(materialBufferHighResUniform_pSpatialUpsampling,    4);
    glUniform1i(inputTexUniform_pSpatialUpsampling,                 2);
    glUniform1i(materialBufferLowResUniform_pSpatialUpsampling,     3);
    glUniform1i(filterRadiusUniform_pSpatialUpsampling,             mFilterRadius);
    glUniform1f(distanceLimit_sqrUniform_pSpatialUpsampling,        mFilterDistanceLimit * mFilterDistanceLimit );
    glUniform1f(normalLimit_sqrUniform_pSpatialUpsampling,          mFilterNormalLimit   * mFilterNormalLimit);
    glUniform1f(materialLimitUniform_pSpatialUpsampling,            mFilterMaterialLimit);

    glUniform1f(lowResDiagUniform_pSpatialUpsampling,  sqrt(float(inputWidth * inputWidth + inputHeight * inputHeight)));

    // normalLimit = cos(90.0 - value)

    glDepthMask(GL_FALSE);

    // x-dir
    glUniform2f(filterDirectionUniform_pSpatialUpsampling, 1.0f/inputWidth, 0);
    
    glBindVertexArray(vao_quad);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);

	//y-dir
	//write blurred result to mTexFilteredXY
    glDrawBuffer(GL_COLOR_ATTACHMENT1);
    glBindTexture(GL_TEXTURE_2D, mTexFilteredX); // result of x-pass
    glUniform2f(filterDirectionUniform_pSpatialUpsampling, 0, 1.0f/inputHeight); 
    
    glBindVertexArray(vao_quad);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);


	glUniform1f(lowResDiagUniform_pSpatialUpsampling,   sqrt(float(WindowWidth * WindowWidth + WindowHeight * WindowHeight)));
	glUniform1i(filterRadiusUniform_pSpatialUpsampling, mFilterIterationRadius);

    for(int i = 0; i < mFilterIterations - 1; i++)
    {
        // x-dir
        glUniform2f(filterDirectionUniform_pSpatialUpsampling, 1.0f/WindowWidth, 0);
        glDrawBuffer(GL_COLOR_ATTACHMENT0_EXT);
        //glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, mTexFilteredXY); // result of xy-pass
        //glUniform1i(inputTexUniform_pSpatialUpsampling, 2);
        
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);

        //y-dir
        //write blurred result to mTexFilteredXY
        glDrawBuffer(GL_COLOR_ATTACHMENT1_EXT);
        //glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, mTexFilteredX); // result of x-pass
        //glUniform1i(inputTexUniform_pSpatialUpsampling, 2);

        glUniform2f(filterDirectionUniform_pSpatialUpsampling, 0, 1.0f/WindowHeight);
        
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);
    }
    
    glDepthMask(GL_TRUE);

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid addSurfaceDetail(GLuint inputTex)
{
    // code

    glBindFramebuffer(GL_FRAMEBUFFER, fboFilter);

    if (inputTex == mTexFilteredXY)
    {
        glDrawBuffer(GL_COLOR_ATTACHMENT0); // draw to mTexFilteredX    
    }
    else
    {
        glDrawBuffer(GL_COLOR_ATTACHMENT1); // draw to mTexFilteredXY
    }

    glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

    glUseProgram(pSurfaceDetail);

    glUniform1i(positionBufferUniform_pSurfaceDetail, 0);
    glUniform1i(normalBufferUniform_pSurfaceDetail,   1);
    glUniform1i(inputTexUniform_pSurfaceDetail,       2);
    glUniform1f(alphaUniform_pSurfaceDetail,          mSurfaceDetailAlpha);
    glUniform3fv(cameraPosWorldSpaceUniform_pSurfaceDetail, 1, &mCamera->getEye()[0]);

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, inputTex);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, getBuffer(NORMAL));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, getBuffer(POSITION));

    glBindVertexArray(vao_quad);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);

    // now copy result to mTexFilteredXY again
    if (inputTex == mTexFilteredXY)
    {
        glDrawBuffer(GL_COLOR_ATTACHMENT1);
        glUseProgram(screen_quad);
        glBindTexture(GL_TEXTURE_2D, mTexFilteredX); // unit 0
        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);
        glUseProgram(0);
    }

    glDepthMask(GL_TRUE);

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid resizeFilter(GLint width, GLint height)
{
    createFilterFBO(width, height);

    upsampleSpatial(getInputTex(), width, height);
}

GLvoid deleteFilter(GLvoid)
{
    if (fboFilter)
    {
        glDeleteFramebuffers(1, &fboFilter);
        fboFilter = 0;
    }
	
    if (mTexFilteredX)
    {
        glDeleteTextures(1, &mTexFilteredX);
        mTexFilteredX = 0;
    }

    if (mTexFilteredXY)
    {
        glDeleteTextures(1, &mTexFilteredXY);
        mTexFilteredXY = 0;
    }

	if (pSpatialUpsampling)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pSpatialUpsampling);

		// ask pSpatialUpsampling how many shaders are attached to you
		glGetProgramiv(pSpatialUpsampling, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pSpatialUpsampling, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pSpatialUpsampling, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for

			free(pShader);
		} // end if

		glDeleteProgram(pSpatialUpsampling);
		pSpatialUpsampling = 0;
		glUseProgram(0);
	} // end if


    if (pSurfaceDetail)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pSurfaceDetail);

		// ask pSurfaceDetail how many shaders are attached to you
		glGetProgramiv(pSurfaceDetail, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pSurfaceDetail, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pSurfaceDetail, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for

			free(pShader);
		} // end if

		glDeleteProgram(pSurfaceDetail);
		pSurfaceDetail = 0;
		glUseProgram(0);
	} // end if 
}

GLuint getResult(GLvoid) { return mTexFilteredXY; }

#endif