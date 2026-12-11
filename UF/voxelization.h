/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef VOXELIZATION_H
#define VOXELIZATION_H

GLuint fboVoxel;
GLuint mBinaryVoxelTexture;

GLuint mVoxelTextureResX = 128;
GLuint mVoxelTextureResY = 128;

GLuint pAtlasToBinaryVoxels;
GLuint textureAtlasSamplerUniform_pAtlasToBinaryVoxels;
GLuint bitmaskSamplerUniform_pAtlasToBinaryVoxels;
GLuint voxelCameraUniform_pAtlasToBinaryVoxels;

GLuint texture0_pAtlasToBinaryVoxels;
GLuint texture1_pAtlasToBinaryVoxels;

GLint createVoxelShaderProgram(void)
{   
    // code

	// atlas to binary
	GLint  iProgramLinkStatus = 0;
	GLint  iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	// *** VERTEX SHADER ***
	GLuint vs = LoadShaders("./media/shaders/AtlasToBinaryVoxels.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	// *** FRAGMENT SHADER ***
	GLuint fs = LoadShaders("./media/shaders/AtlasToBinaryVoxels.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}

	// *** SHADER PROGRAM ***
	// create
	pAtlasToBinaryVoxels = glCreateProgram();

	glAttachShader(pAtlasToBinaryVoxels, vs);
	glAttachShader(pAtlasToBinaryVoxels, fs);

	// prlinking binding to vertex attribute //
	glBindAttribLocation(pAtlasToBinaryVoxels, AMC_ATTRIBUTE_POSITION, "vPosition");
	

	// link the shader 
	glLinkProgram(pAtlasToBinaryVoxels);
	glGetProgramiv(pAtlasToBinaryVoxels, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pAtlasToBinaryVoxels, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pAtlasToBinaryVoxels, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Atlas To Binary - Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	glDetachShader(pAtlasToBinaryVoxels, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pAtlasToBinaryVoxels, fs);
	glDeleteShader(fs);
	fs = 0;

	// postlinking receiving uniform location
	textureAtlasSamplerUniform_pAtlasToBinaryVoxels = glGetUniformLocation(pAtlasToBinaryVoxels, "textureAtlas");
	bitmaskSamplerUniform_pAtlasToBinaryVoxels      = glGetUniformLocation(pAtlasToBinaryVoxels, "bitmask");
	voxelCameraUniform_pAtlasToBinaryVoxels 	    = glGetUniformLocation(pAtlasToBinaryVoxels, "viewProjMatrixVoxelCam");
	
    return 0;
}

void createAndAttachVoxelTextures(void)
{
   	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
 
	int voxelTextureWidth  	= mVoxelTextureResX;
	int voxelTextureHeight 	= mVoxelTextureResY;

   	mBinaryVoxelTexture = createEmpty2DTexture(voxelTextureWidth, voxelTextureHeight, GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT);

   	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mBinaryVoxelTexture, 0);
}

void createVoxelFBO(void)
{
    // Binary voxel texture
    
	glGenFramebuffers(1, &fboVoxel);
	glBindFramebuffer(GL_FRAMEBUFFER, fboVoxel);
	glDrawBuffer(GL_COLOR_ATTACHMENT0);

	createAndAttachVoxelTextures();

	// debug
	//fprintf(gpFile, "[FBO Status] Voxel: %s\n", checkFramebufferStatus().c_str());
}


GLint PrepareVoxelizationPipeline(void)
{	
	// shader program
	if (createVoxelShaderProgram() < 0) // need to check loader shader call when no file is there
	{
		// debug
		fprintf(gpFile, "Creating Voxel Shader Failed.Exitting Now...\n");
		return -1;
	}

	// buffers

	// fbo
	createVoxelFBO();

	return 0;
}

void voxelize(void)
{
    // code

   	glBindFramebuffer(GL_FRAMEBUFFER, fboVoxel);
   	// write to:
   	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mBinaryVoxelTexture, 0);
   	glDrawBuffer(GL_COLOR_ATTACHMENT0); 

    // clear unsigned int texture bound to fboVoxel
	//GLuint in[4] = {0, 0, 0, 0};
    //glClearBufferuiv(GL_COLOR, 0, in);
	glViewport(0, 0, mVoxelTextureResX, mVoxelTextureResY);
    glClearColorIuiEXT(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
	
   	glEnable(GL_COLOR_LOGIC_OP);
   	glLogicOp(GL_OR); // fragments are ORed
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
    
    glUseProgram(pAtlasToBinaryVoxels);

	// debug
	/*fprintf(gpFile, "\n");
	fprintf(gpFile, "Voxel Camera - View Projection Matrix\n");
	fprintf(gpFile, "\n");
	coutMatrixFloat(&getViewProjectionMatrix()[0][0]);
	fprintf(gpFile, "\n");

   	// debug
	fprintf(gpFile, "\n");
	fprintf(gpFile, "Voxel Camera - View Matrix\n");
	fprintf(gpFile, "\n");
	coutMatrixFloat(&getViewMatrix()[0][0]);
	fprintf(gpFile, "\n");

   	// debug
	fprintf(gpFile, "\n");
	fprintf(gpFile, "Voxel Camera - Projection Matrix\n");
	fprintf(gpFile, "\n");
	coutMatrixFloat(getProjectionMatrix());
	fprintf(gpFile, "\n");*/

    glUniform1i(textureAtlasSamplerUniform_pAtlasToBinaryVoxels, 0); // slot 0
    glUniform1i(bitmaskSamplerUniform_pAtlasToBinaryVoxels,      1); // slot 1
    glUniformMatrix4fv(voxelCameraUniform_pAtlasToBinaryVoxels,  1, GL_FALSE, &getViewProjectionMatrix()[0][0]);

    // bind one-dim. lookup texture that is used in the shader for determining
    // the position of the filled voxels within the voxel grid
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_1D, texturePoolGet("bitmaskOR"));


	for (int i = 0; i < MAX_OBJECTS; i++)
    {
		glActiveTexture(GL_TEXTURE0);
		// read from position atlas
		glBindTexture(GL_TEXTURE_2D, getAtlasTexture(i));

		// debug
		//fprintf(gpFile, "Num Pixels %d\n", getModel(i).pNumPixels);

		// render vertices (one for each alid atlas texel)
		glBindVertexArray(getModel(i).vao_pixels);
		glDrawArrays(GL_POINTS, 0, getModel(i).pNumPixels);
		glBindVertexArray(0);
	}

    glUseProgram(0);

    glDisable(GL_COLOR_LOGIC_OP);

    //glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void prepareVoxels(void)
{
	// Voxelization
	// 1. Compute scene bounding box
	// 2. Create 1D bit mask texture
	// 3. Compute Voxel Texture Data
	      // initialize voxel camera
		  // set voxel camera
	// 4. Voxelize - Bind with Texture Atlas render pixels in voxel FBO
	

	// 1. compute scene bounding box
    computeSceneBoundingBox();
	// 2. Create 1D bit mask texture
	create1DBitmaskOR();
	// 3. Compute Voxel Texture Data
	// initialize voxel camera
	initializeVoxelCamera();
	// set voxel camera
	computeVoxelTextureData( mSceneBoundingBoxDimension[0],  mSceneBoundingBoxDimension[1],  mSceneBoundingBoxDimension[2],
							 mSceneBoundingBoxCenter[0],     mSceneBoundingBoxCenter[1],     mSceneBoundingBoxCenter[2],
							 128 );
	// 4. Voxelize
	voxelize();
}

GLuint getVoxelTexture(GLvoid)
{
	return mBinaryVoxelTexture;
}

GLuint getVoxelTextureRes(GLvoid)
{
	return mVoxelTextureResX;
}

void deleteVoxels(void)
{
    if (mBinaryVoxelTexture)
    {
        glDeleteTextures(1, &mBinaryVoxelTexture);
        mBinaryVoxelTexture = 0;
    }

    if (fboVoxel)
    {
        glDeleteFramebuffers(1, &fboVoxel);
        fboVoxel = 0;
    }
}

#endif