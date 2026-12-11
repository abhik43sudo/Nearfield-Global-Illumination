/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef INDIRECT_H
#define INDIRECT_H

// Itersection Test

GLuint pIntersectMipmap;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint envMapUniform_pIntersectMipmap;
GLuint voxelTextureUniform_pIntersectMipmap;
GLuint bitmaskXORRaysUniform_pIntersectMipmap;
GLuint maxMipMapLevelUniform_pIntersectMipmap;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap;
GLuint voxelizingDirectionUniform_pIntersectMipmap;
GLuint voxelDiagonalUniform_pIntersectMipmap;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap;
GLuint samplingSequenceUniform_pIntersectMipmap;
GLuint radiusUniform_pIntersectMipmap;
GLuint stepsUniform_pIntersectMipmap;
GLuint spreadUniform_pIntersectMipmap;
GLuint useRandRayUniform_pIntersectMipmap;
GLuint occlusionStrengthUniform_pIntersectMipmap;
GLuint envMapBrightnessUniform_pIntersectMipmap;
GLuint lightRotationAngleUniform_pIntersectMipmap;
GLuint invRaysUniform_pIntersectMipmap;
GLuint randTexSizeUniform_pIntersectMipmap;
GLuint randTexUniform_pIntersectMipmap;


GLuint dEpsUniform_pIntersectMipmap;
GLuint worldPosCameraUniform_pIntersectMipmap;


// Reflective Shadow Maps
GLuint pSpotLookupFs;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookupFs;
GLuint hitRayOriginBufferUniform_pSpotLookupFs;
GLuint positionSpotMapUniform_pSpotLookupFs;
GLuint colorSpotMapUniform_pSpotLookupFs;
GLuint normalSpotMapUniform_pSpotLookupFs;
GLuint voxelDiagonalUniform_pSpotLookupFs;
GLuint distanceThresholdScaleUniform_pSpotLookupFs;
GLuint samplerContribUniform_pSpotLookupFs;
GLuint normalCheckUniform_pSpotLookupFs;
GLuint currentRayUniform_pSpotLookupFs;
GLuint mapLookupMatrixUniform_pSpotLookupFs;
GLuint spotDirectionUniform_pSpotLookupFs;
GLuint pixelSide_zNearUniform_pSpotLookupFs;


std::vector<GLuint> mIndirectLightResultBuffer;
std::vector<GLuint> mIntermediateBuffer;
std::vector<GLuint> mHitBuffer; 

std::vector<GLuint> mSpotMapLookUpResult;

BufferSize mCurrentBufferSize; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight;

GLuint mTexRand2D; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero;
GLuint samplerTexUniform_pClampToZero;
GLuint currentRayUniform_pClampToZero;

float sampleContrib;
float voxelDiagonal;

GLuint fboWorldRays;
std::vector<GLuint> mWorldRaysBuffer;

GLint createIndirectLightShaderProgram(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;
	GLuint cs = 0;

    // INTERSECTION TEST 

	cs = LoadShaders("./media/shaders/IntersectionTestMipmap.cs", GL_COMPUTE_SHADER);
	if (!cs)
	{
        return -1;
	}


	pIntersectMipmap = glCreateProgram();

	glAttachShader(pIntersectMipmap, cs);
	
	glLinkProgram(pIntersectMipmap);

	glGetProgramiv(pIntersectMipmap, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Intersection Test Mipmap Compute Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap, cs);
	glDeleteShader(cs);
	cs = 0;
    
	envMapUniform_pIntersectMipmap                          	= glGetUniformLocation(pIntersectMipmap, "envMap");
	voxelTextureUniform_pIntersectMipmap                    	= glGetUniformLocation(pIntersectMipmap, "voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap                  	= glGetUniformLocation(pIntersectMipmap, "bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap                  	= glGetUniformLocation(pIntersectMipmap, "maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap    	= glGetUniformLocation(pIntersectMipmap, "viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap = glGetUniformLocation(pIntersectMipmap, "inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap             	= glGetUniformLocation(pIntersectMipmap, "voxelizingDirection");
	voxelDiagonalUniform_pIntersectMipmap                   	= glGetUniformLocation(pIntersectMipmap, "voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap        	= glGetUniformLocation(pIntersectMipmap, "voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap          	= glGetUniformLocation(pIntersectMipmap, "voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap                	= glGetUniformLocation(pIntersectMipmap, "samplingSequence");
	radiusUniform_pIntersectMipmap                          	= glGetUniformLocation(pIntersectMipmap, "radius");
	stepsUniform_pIntersectMipmap                           	= glGetUniformLocation(pIntersectMipmap, "steps");
	spreadUniform_pIntersectMipmap                          	= glGetUniformLocation(pIntersectMipmap, "spread");
	useRandRayUniform_pIntersectMipmap                      	= glGetUniformLocation(pIntersectMipmap, "useRandRay");
	occlusionStrengthUniform_pIntersectMipmap               	= glGetUniformLocation(pIntersectMipmap, "occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap                	= glGetUniformLocation(pIntersectMipmap, "envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap             	 	= glGetUniformLocation(pIntersectMipmap, "lightRotationAngle");
	invRaysUniform_pIntersectMipmap                         	= glGetUniformLocation(pIntersectMipmap, "invRays");
	randTexSizeUniform_pIntersectMipmap						    = glGetUniformLocation(pIntersectMipmap, "randTexSize");
	randTexUniform_pIntersectMipmap								= glGetUniformLocation(pIntersectMipmap, "randTex");


	// HIT POT SPOT LOOKUP


	// vertex fragment shader set

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;


	vs = LoadShaders("./media/shaders/HitPointSpotLookup.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}
	
	fs = LoadShaders("./media/shaders/HitPointSpotLookup.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookupFs = glCreateProgram();

	glAttachShader(pSpotLookupFs, vs);
	glAttachShader(pSpotLookupFs, fs);


	glBindAttribLocation(pSpotLookupFs, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookupFs, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookupFs);
	glGetProgramiv(pSpotLookupFs, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookupFs, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookupFs, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookupFs, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookupFs, fs);
	glDeleteShader(fs);
	fs = 0;
	

    hitBufferUniform_pSpotLookupFs                = glGetUniformLocation(pSpotLookupFs, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookupFs       = glGetUniformLocation(pSpotLookupFs, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookupFs          = glGetUniformLocation(pSpotLookupFs, "positionSpotMap");
    normalSpotMapUniform_pSpotLookupFs            = glGetUniformLocation(pSpotLookupFs, "normalSpotMap");
	colorSpotMapUniform_pSpotLookupFs             = glGetUniformLocation(pSpotLookupFs, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookupFs          = glGetUniformLocation(pSpotLookupFs, "mapLookupMatrix");
	samplerContribUniform_pSpotLookupFs           = glGetUniformLocation(pSpotLookupFs, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookupFs   = glGetUniformLocation(pSpotLookupFs, "distanceThresholdScale");
	voxelDiagonalUniform_pSpotLookupFs            = glGetUniformLocation(pSpotLookupFs, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookupFs          = glGetUniformLocation(pSpotLookupFs, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookupFs            = glGetUniformLocation(pSpotLookupFs, "spotDirection");
    normalCheckUniform_pSpotLookupFs              = glGetUniformLocation(pSpotLookupFs, "normalCheck");
    
	currentRayUniform_pSpotLookupFs				= glGetUniformLocation(pSpotLookupFs, "currentRay");


	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero = glCreateProgram();

	glAttachShader(pClampToZero, vs);
	glAttachShader(pClampToZero, fs);

	glBindAttribLocation(pClampToZero, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero);
	glGetProgramiv(pClampToZero, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero	= glGetUniformLocation(pClampToZero, "tex");
	currentRayUniform_pClampToZero	= glGetUniformLocation(pClampToZero, "currentRay");


	mCurrentBufferSize = FULL;

    return 0;
}

GLvoid createIndirectLightFBO(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer.at(QUARTER));
	}
	
	if (mHitBuffer.size() > 0)
	{
		if (glIsTexture(mHitBuffer.at(FULL)))
		glDeleteTextures(1, &mHitBuffer.at(FULL));

		if (glIsTexture(mHitBuffer.at(HALF)))
		glDeleteTextures(1, &mHitBuffer.at(HALF));

		if (glIsTexture(mHitBuffer.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer.at(QUARTER));
	}

	if (mIntermediateBuffer.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer.at(FULL));

		if (glIsTexture(mIntermediateBuffer.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer.at(HALF));

		if (glIsTexture(mIntermediateBuffer.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer.at(QUARTER));
	}

	if (mWorldRaysBuffer.size() > 0)
	{
		if (glIsTexture(mWorldRaysBuffer.at(FULL)))
		glDeleteTextures(1, &mWorldRaysBuffer.at(FULL));

		if (glIsTexture(mWorldRaysBuffer.at(HALF)))
		glDeleteTextures(1, &mWorldRaysBuffer.at(HALF));

		if (glIsTexture(mWorldRaysBuffer.at(QUARTER)))
		glDeleteTextures(1, &mWorldRaysBuffer.at(QUARTER));
	}

	if (mSpotMapLookUpResult.size() > 0)
	{
		if (glIsTexture(mSpotMapLookUpResult.at(FULL)))
		glDeleteTextures(1, &mSpotMapLookUpResult.at(FULL));

		if (glIsTexture(mSpotMapLookUpResult.at(HALF)))
		glDeleteTextures(1, &mSpotMapLookUpResult.at(HALF));

		if (glIsTexture(mSpotMapLookUpResult.at(QUARTER)))
		glDeleteTextures(1, &mSpotMapLookUpResult.at(QUARTER));	
	}

	if (fboIndirectLight)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0); // indirect light
	}


	// create empty textures

	// FULL res
	mIndirectLightResultBuffer.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// HALF 
	mIndirectLightResultBuffer.push_back(createEmpty2DTexture(width/2, height/2, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// QUARTER
	mIndirectLightResultBuffer.push_back(createEmpty2DTexture(width/4, height/4, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));

	// buffer for bounce ray hit positions
	mHitBuffer.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays, GL_RGBA16F, mNumRays)); 
	mHitBuffer.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays, GL_RGBA16F, mNumRays));
	mHitBuffer.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays, GL_RGBA16F, mNumRays));

	// direct occlusion
	mIntermediateBuffer.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays, GL_RGBA16F, mNumRays));
	mIntermediateBuffer.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays, GL_RGBA16F, mNumRays));
	mIntermediateBuffer.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays, GL_RGBA16F, mNumRays));


	mWorldRaysBuffer.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays, GL_RGBA16F, mNumRays)); 
	mWorldRaysBuffer.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays, GL_RGBA16F, mNumRays));
	mWorldRaysBuffer.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays, GL_RGBA16F, mNumRays));

	mSpotMapLookUpResult.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays, GL_RGBA16F, mNumRays)); 
	mSpotMapLookUpResult.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays, GL_RGBA16F, mNumRays));
	mSpotMapLookUpResult.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays, GL_RGBA16F, mNumRays));


	mBufferWidth.clear();
	mBufferWidth.push_back(width);
	mBufferWidth.push_back(width/2);
	mBufferWidth.push_back(width/4);
	mBufferHeight.clear();
	mBufferHeight.push_back(height);
	mBufferHeight.push_back(height/2);
	mBufferHeight.push_back(height/4);

	// fbo
	glGenFramebuffers(1, &fboIndirectLight);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer.at(mCurrentBufferSize), 0); // indirect light
	
	// debug
	// error checking
	fprintf(gpFile, "[FBO Status] Indirect Light: %s\n", checkFramebufferStatus().c_str());
	
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid createRandom2DTexture(GLvoid)
{
   if(glIsTexture(mTexRand2D))
      glDeleteTextures(1, &mTexRand2D);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize;

	std::vector<GLfloat> data;
	for(GLint i = 0; i < size*size; i++)
	{
		GLfloat rnd1 = (GLfloat)rand() / RAND_MAX; 
		GLfloat rnd2 = (GLfloat)rand() / RAND_MAX; 
		GLfloat rnd3 = (GLfloat)rand() / RAND_MAX;  

		data.push_back(rnd1);
		data.push_back(rnd2);
		data.push_back(rnd3);
	}

	// assign random-data to new empty tex
	mTexRand2D = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

GLvoid createSamplingSequence(GLvoid)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence[j][i] = 0; 
		}

	if(mHammersleySequence2D) delete[] mHammersleySequence2D; 
	mHammersleySequence2D = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence[j][i]   = mHammersleySequence2D[i/2].x;
			mSamplingSequence[j][i+1] = mHammersleySequence2D[i/2].y;
		}
	}
}

GLint PrepareIndirectLightPipeline(GLvoid)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor   = 20.0;
	mNumRays                    = 12;
	mDistanceThresholdScale     = 1.0;
	normalCheckForLightLookup   = true;
	mRandomPatternSize          = 16;
	mMaxMipmapLevel				= computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale   = 0.6f;
	mVoxelOffsetNormalScale     = 0.8f;
	mRadius                     = 2.0;
	mNumSteps                   = 52;
	mSpread                     = 1.0;
	mUseRandomRays              = true;
	mOcclusionStrength          = 1.0;
	mEnvMapBrightness           = 5.0;

	sampleContrib				= 0.0;
	voxelDiagonal				= 0.0;

	create2DBitmaskXORRays();

	createRandom2DTexture();

	createSamplingSequence();

    // shader program
    if (createIndirectLightShaderProgram() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Shader Program Failed. Exitting Now...\n");
		return -1;     
    }
	
    // buffers

    // fbo
    createIndirectLightFBO(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly(int currentray)
{
	glUseProgram(pSpotLookupFs);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glBindImageTexture(0, mHitBuffer.at(mCurrentBufferSize), 0, GL_FALSE, currentray, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookupFs, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookupFs, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookupFs, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookupFs, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookupFs, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookupFs, sampleContrib);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookupFs, mDistanceThresholdScale); 

		glUniform3fv(spotDirectionUniform_pSpotLookupFs, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonalUniform_pSpotLookupFs, voxelDiagonal); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookupFs, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookupFs, normalCheckForLightLookup);

		glUniform1i(currentRayUniform_pSpotLookupFs, currentray);


		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);
}

GLvoid prepareIndirectLight(GLvoid)
{
	// code


   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib = mIndirectLightScaleFactor / mNumRays;

	
	glViewport(0, 0, mBufferWidth.at(mCurrentBufferSize), mBufferHeight.at(mCurrentBufferSize));

	glClearColor(0, 0, 0, 0);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glDisable(GL_DEPTH_TEST);


	// intersection

	TimerQueryBeginQuery(INTERSECT_QUERY);

      	//  (intersection shader sets P.z = 100 if no hit )

		glUseProgram(pIntersectMipmap);

		glBindImageTexture(0, mGBuffer.at(mCurrentBufferSize).at(POSITION), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA16F);
		
		glBindImageTexture(1, mGBuffer.at(mCurrentBufferSize).at(NORMAL),   0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap, 5);

		glActiveTexture(GL_TEXTURE6);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap, 6);

		glActiveTexture(GL_TEXTURE7);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap, 7);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap, mMaxMipmapLevel);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonalUniform_pIntersectMipmap, voxelDiagonal);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap, mVoxelOffsetCosThetaScale);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap, mVoxelOffsetNormalScale);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap, mNumRays, mSamplingSequence[mNumRays-1]);

		glUniform1f(radiusUniform_pIntersectMipmap, mRadius);

		glUniform1i(stepsUniform_pIntersectMipmap, mNumSteps);

		glUniform1f(spreadUniform_pIntersectMipmap, mSpread);

		glUniform1f(useRandRayUniform_pIntersectMipmap, mUseRandomRays);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap, 	mOcclusionStrength);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap, 	mEnvMapBrightness);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap, 1.0 / mNumRays);

		glUniform1i(randTexSizeUniform_pIntersectMipmap, mRandomPatternSize);

		glActiveTexture(GL_TEXTURE8);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D);
		glUniform1i(randTexUniform_pIntersectMipmap, 8);
		

		glBindImageTexture(2, mHitBuffer.at(mCurrentBufferSize),          0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);
		
		glBindImageTexture(3, mIntermediateBuffer.at(mCurrentBufferSize), 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);

		glBindImageTexture(4, mWorldRaysBuffer.at(mCurrentBufferSize),    0, GL_TRUE, 0, GL_READ_ONLY, GL_RGBA16F);


		glDispatchCompute(WindowWidth/8, WindowHeight/8, mNumRays);

		//glMemoryBarrier(GL_ALL_BARRIER_BITS);
		
		// hit positions for current ray are now in mHitBuffer
		// and directional occlusion value is accumulated in intermediate buffer 0

	TimerQueryEndQuery(INTERSECT_QUERY);


	// spot map lookup

	// render to fbo indirect light

	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight);

	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	glClear(GL_COLOR_BUFFER_BIT);

	glBlendFunc(GL_ONE, GL_ONE);
	glEnable(GL_BLEND);

	TimerQueryBeginQuery(SPOT_LOOK_UP_QUERY);

		for(unsigned int i = 0; i < mNumRays; i++)
		{  
			// bounce light:
			if(mIndirectLightScaleFactor > 0.0001f)
			{
				spotLookupDrawOnly(i);
			}
		}

	TimerQueryEndQuery(SPOT_LOOK_UP_QUERY);
	


	// clamp to zero

	TimerQueryBeginQuery(CLAMP_TO_ZERO_QUERY);

		for (unsigned int i = 0; i < mNumRays; i++)
		{
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			// add directional occlusion component to indirect light buffer (is bound)
			// while clamping the RGB value to a minimal value of zero

			glUseProgram(pClampToZero); // uses program

			// read from mIntermediateBuffer 
			// (holds directional occlusion which has potential negative values 
			//  if high occlusion strength is set)
			glBindImageTexture(0, mIntermediateBuffer.at(mCurrentBufferSize), 0, GL_FALSE, i, GL_READ_ONLY, GL_RGBA16F);	

			glUniform1i(currentRayUniform_pClampToZero, i);

			glBindVertexArray(vao_quad);
			glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
			glBindVertexArray(0);
			
		}
    
	TimerQueryEndQuery(CLAMP_TO_ZERO_QUERY);
	


   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

GLvoid resizeIndirectLight(GLint width, GLint height)
{
	createIndirectLightFBO(width, height);

	prepareIndirectLight();
}

GLvoid setBufferSize(BufferSize size, GLint width, GLint height)
{
	/*if (size != mCurrentBufferSize)
	{
		mCurrentBufferSize = size;

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer.at(mCurrentBufferSize), 0);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	prepareIndirectLight();*/

	mCurrentBufferSize = size;

	createIndirectLightFBO(width, height);

	prepareIndirectLight();
}

GLvoid deleteIndirectLight(GLvoid)
{
	if (fboIndirectLight)
	{
		glDeleteFramebuffers(1, &fboIndirectLight);
		fboIndirectLight = 0;
	}
	
	if (fboWorldRays)
	{
		glDeleteFramebuffers(1, &fboWorldRays);
		fboWorldRays = 0;
	}

	if (mTexRand2D)
	{
		glDeleteTextures(1, &mTexRand2D);
		mTexRand2D = 0;
	}

	if (pIntersectMipmap)
	{
		glDeleteProgram(pIntersectMipmap);
		pIntersectMipmap = 0;
	} 

	if (pSpotLookupFs)
	{
		glDeleteProgram(pSpotLookupFs);
		pSpotLookupFs = 0;
	}
	
	if (pClampToZero)
	{
		glDeleteProgram(pClampToZero);
		pClampToZero = 0;
	}
}	

GLuint getIndirectLightResult(GLvoid) { return mIndirectLightResultBuffer.at(mCurrentBufferSize); }
GLint  getCurrentBufferWidth(GLvoid)  { return mBufferWidth.at(mCurrentBufferSize); }
GLint  getCurrentBufferHeight(GLvoid) { return mBufferHeight.at(mCurrentBufferSize); }

GLuint isIndirectLightBufferFilled(GLvoid) { return mIndirectLightResultBuffer.size(); }

#endif
