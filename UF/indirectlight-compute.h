#ifndef INDIRECT_COMPUTE_H
#define INDIRECT_COMPUTE_H

// Itersection Test

GLuint pIntersectMipmap_compute;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint envMapUniform_pIntersectMipmap_compute;
GLuint voxelTextureUniform_pIntersectMipmap_compute;
GLuint bitmaskXORRaysUniform_pIntersectMipmap_compute;
GLuint maxMipMapLevelUniform_pIntersectMipmap_compute;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute;
GLuint voxelizingDirectionUniform_pIntersectMipmap_compute;
GLuint voxelDiagonal_computeUniform_pIntersectMipmap_compute;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap_compute;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap_compute;
GLuint samplingSequenceUniform_pIntersectMipmap_compute;
GLuint radiusUniform_pIntersectMipmap_compute;
GLuint stepsUniform_pIntersectMipmap_compute;
GLuint spreadUniform_pIntersectMipmap_compute;
GLuint useRandRayUniform_pIntersectMipmap_compute;
GLuint occlusionStrengthUniform_pIntersectMipmap_compute;
GLuint envMapBrightnessUniform_pIntersectMipmap_compute;
GLuint lightRotationAngleUniform_pIntersectMipmap_compute;
GLuint invRaysUniform_pIntersectMipmap_compute;
GLuint randTexSizeUniform_pIntersectMipmap_compute;
GLuint randTexUniform_pIntersectMipmap_compute;


GLuint dEpsUniform_pIntersectMipmap_compute;
GLuint worldPosCameraUniform_pIntersectMipmap_compute;


// Reflective Shadow Maps
GLuint pSpotLookupFs_compute;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookupFs_compute;
GLuint hitRayOriginBufferUniform_pSpotLookupFs_compute;
GLuint positionSpotMapUniform_pSpotLookupFs_compute;
GLuint colorSpotMapUniform_pSpotLookupFs_compute;
GLuint normalSpotMapUniform_pSpotLookupFs_compute;
GLuint voxelDiagonal_computeUniform_pSpotLookupFs_compute;
GLuint distanceThresholdScaleUniform_pSpotLookupFs_compute;
GLuint samplerContribUniform_pSpotLookupFs_compute;
GLuint normalCheckUniform_pSpotLookupFs_compute;
GLuint currentRayUniform_pSpotLookupFs_compute;
GLuint mapLookupMatrixUniform_pSpotLookupFs_compute;
GLuint spotDirectionUniform_pSpotLookupFs_compute;
GLuint pixelSide_zNearUniform_pSpotLookupFs_compute;


std::vector<GLuint> mIndirectLightResultBuffer_compute;
std::vector<GLuint> mIntermediateBuffer_compute;
std::vector<GLuint> mHitBuffer_compute; 
std::vector<GLuint> mSpotMapLookUpResult_compute;
BufferSize mCurrentBufferSize_compute; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth_compute;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight_compute; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight_compute;

GLuint mTexRand2D_compute; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D_compute; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero_compute;
GLuint samplerTexUniform_pClampToZero_compute;
GLuint currentRayUniform_pClampToZero_compute;

float sampleContrib_compute;
float voxelDiagonal_compute;

GLuint fboWorldRays_compute;
std::vector<GLuint> mWorldRaysBuffer_compute;

GLfloat   	mIndirectLightScaleFactor_compute;  	//scales brightness
GLint     	mNumRays_compute;
GLfloat   	mDistanceThresholdScale_compute;  	// Offsets for voxel intersection
bool      	normalCheckForLightLookup_compute;
GLint     	mRandomPatternSize_compute;   		// random texture
GLint 	 	mMaxMipmapLevel_compute;
GLfloat   	mVoxelOffsetCosThetaScale_compute; 	// Offsets for voxel intersection
GLfloat   	mVoxelOffsetNormalScale_compute; 		// Offsets for voxel intersection
GLfloat   	mSamplingSequence_compute[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   	mRadius_compute;
GLint     	mNumSteps_compute;
GLfloat   	mSpread_compute;
bool      	mUseRandomRays_compute;
GLfloat   	mOcclusionStrength_compute;
GLfloat   	mEnvMapBrightness_compute;

GLint createIndirectLightShaderProgram_compute(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;
	GLuint cs = 0;

    // INTERSECTION TEST 

	cs = LoadShaders("./media/shaders/IntersectionTestMipmap-compute.cs", GL_COMPUTE_SHADER);
	if (!cs)
	{
        return -1;
	}


	pIntersectMipmap_compute = glCreateProgram();

	glAttachShader(pIntersectMipmap_compute, cs);
	
	glLinkProgram(pIntersectMipmap_compute);

	glGetProgramiv(pIntersectMipmap_compute, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap_compute, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap_compute, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Compute : Intersection Test Mipmap Compute Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap_compute, cs);
	glDeleteShader(cs);
	cs = 0;
    
	envMapUniform_pIntersectMipmap_compute                          	= glGetUniformLocation(pIntersectMipmap_compute, "envMap");
	voxelTextureUniform_pIntersectMipmap_compute                    	= glGetUniformLocation(pIntersectMipmap_compute, "voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap_compute                  	= glGetUniformLocation(pIntersectMipmap_compute, "bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap_compute                  	= glGetUniformLocation(pIntersectMipmap_compute, "maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute    	= glGetUniformLocation(pIntersectMipmap_compute, "viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute = glGetUniformLocation(pIntersectMipmap_compute, "inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap_compute             	= glGetUniformLocation(pIntersectMipmap_compute, "voxelizingDirection");
	voxelDiagonal_computeUniform_pIntersectMipmap_compute                = glGetUniformLocation(pIntersectMipmap_compute, "voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap_compute        	= glGetUniformLocation(pIntersectMipmap_compute, "voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap_compute          	= glGetUniformLocation(pIntersectMipmap_compute, "voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap_compute                	= glGetUniformLocation(pIntersectMipmap_compute, "samplingSequence");
	radiusUniform_pIntersectMipmap_compute                          	= glGetUniformLocation(pIntersectMipmap_compute, "radius");
	stepsUniform_pIntersectMipmap_compute                           	= glGetUniformLocation(pIntersectMipmap_compute, "steps");
	spreadUniform_pIntersectMipmap_compute                          	= glGetUniformLocation(pIntersectMipmap_compute, "spread");
	useRandRayUniform_pIntersectMipmap_compute                      	= glGetUniformLocation(pIntersectMipmap_compute, "useRandRay");
	occlusionStrengthUniform_pIntersectMipmap_compute               	= glGetUniformLocation(pIntersectMipmap_compute, "occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap_compute                	= glGetUniformLocation(pIntersectMipmap_compute, "envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap_compute             	 	= glGetUniformLocation(pIntersectMipmap_compute, "lightRotationAngle");
	invRaysUniform_pIntersectMipmap_compute                         	= glGetUniformLocation(pIntersectMipmap_compute, "invRays");
	randTexSizeUniform_pIntersectMipmap_compute						    = glGetUniformLocation(pIntersectMipmap_compute, "randTexSize");
	randTexUniform_pIntersectMipmap_compute								= glGetUniformLocation(pIntersectMipmap_compute, "randTex");


	// HIT POT SPOT LOOKUP


	// vertex fragment shader set

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;


	vs = LoadShaders("./media/shaders/HitPointSpotLookup-compute.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}
	
	fs = LoadShaders("./media/shaders/HitPointSpotLookup-compute.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookupFs_compute = glCreateProgram();

	glAttachShader(pSpotLookupFs_compute, vs);
	glAttachShader(pSpotLookupFs_compute, fs);


	glBindAttribLocation(pSpotLookupFs_compute, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookupFs_compute, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookupFs_compute);
	glGetProgramiv(pSpotLookupFs_compute, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookupFs_compute, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookupFs_compute, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Compute : Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookupFs_compute, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookupFs_compute, fs);
	glDeleteShader(fs);
	fs = 0;
	

    hitBufferUniform_pSpotLookupFs_compute                = glGetUniformLocation(pSpotLookupFs_compute, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookupFs_compute       = glGetUniformLocation(pSpotLookupFs_compute, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookupFs_compute          = glGetUniformLocation(pSpotLookupFs_compute, "positionSpotMap");
    normalSpotMapUniform_pSpotLookupFs_compute            = glGetUniformLocation(pSpotLookupFs_compute, "normalSpotMap");
	colorSpotMapUniform_pSpotLookupFs_compute             = glGetUniformLocation(pSpotLookupFs_compute, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookupFs_compute          = glGetUniformLocation(pSpotLookupFs_compute, "mapLookupMatrix");
	samplerContribUniform_pSpotLookupFs_compute           = glGetUniformLocation(pSpotLookupFs_compute, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookupFs_compute   = glGetUniformLocation(pSpotLookupFs_compute, "distanceThresholdScale");
	voxelDiagonal_computeUniform_pSpotLookupFs_compute    = glGetUniformLocation(pSpotLookupFs_compute, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookupFs_compute          = glGetUniformLocation(pSpotLookupFs_compute, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookupFs_compute            = glGetUniformLocation(pSpotLookupFs_compute, "spotDirection");
    normalCheckUniform_pSpotLookupFs_compute              = glGetUniformLocation(pSpotLookupFs_compute, "normalCheck");
    
	currentRayUniform_pSpotLookupFs_compute				= glGetUniformLocation(pSpotLookupFs_compute, "currentRay");


	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero-compute.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero-compute.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero_compute = glCreateProgram();

	glAttachShader(pClampToZero_compute, vs);
	glAttachShader(pClampToZero_compute, fs);

	glBindAttribLocation(pClampToZero_compute, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero_compute, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero_compute);
	glGetProgramiv(pClampToZero_compute, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero_compute, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero_compute, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Compute : Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero_compute, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero_compute, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero_compute	= glGetUniformLocation(pClampToZero_compute, "tex");
	currentRayUniform_pClampToZero_compute	= glGetUniformLocation(pClampToZero_compute, "currentRay");


	mCurrentBufferSize_compute = FULL;

    return 0;
}

GLvoid createIndirectLightFBO_compute(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer_compute.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer_compute.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_compute.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer_compute.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_compute.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer_compute.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_compute.at(QUARTER));
	}
	
	if (mHitBuffer_compute.size() > 0)
	{
		if (glIsTexture(mHitBuffer_compute.at(FULL)))
		glDeleteTextures(1, &mHitBuffer_compute.at(FULL));

		if (glIsTexture(mHitBuffer_compute.at(HALF)))
		glDeleteTextures(1, &mHitBuffer_compute.at(HALF));

		if (glIsTexture(mHitBuffer_compute.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer_compute.at(QUARTER));
	}

	if (mIntermediateBuffer_compute.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer_compute.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer_compute.at(FULL));

		if (glIsTexture(mIntermediateBuffer_compute.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer_compute.at(HALF));

		if (glIsTexture(mIntermediateBuffer_compute.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer_compute.at(QUARTER));
	}

	if (mWorldRaysBuffer_compute.size() > 0)
	{
		if (glIsTexture(mWorldRaysBuffer_compute.at(FULL)))
		glDeleteTextures(1, &mWorldRaysBuffer_compute.at(FULL));

		if (glIsTexture(mWorldRaysBuffer_compute.at(HALF)))
		glDeleteTextures(1, &mWorldRaysBuffer_compute.at(HALF));

		if (glIsTexture(mWorldRaysBuffer_compute.at(QUARTER)))
		glDeleteTextures(1, &mWorldRaysBuffer_compute.at(QUARTER));
	}

	if (mSpotMapLookUpResult_compute.size() > 0)
	{
		if (glIsTexture(mSpotMapLookUpResult_compute.at(FULL)))
		glDeleteTextures(1, &mSpotMapLookUpResult_compute.at(FULL));

		if (glIsTexture(mSpotMapLookUpResult_compute.at(HALF)))
		glDeleteTextures(1, &mSpotMapLookUpResult_compute.at(HALF));

		if (glIsTexture(mSpotMapLookUpResult_compute.at(QUARTER)))
		glDeleteTextures(1, &mSpotMapLookUpResult_compute.at(QUARTER));	
	}

	if (fboIndirectLight_compute)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_compute);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0); // indirect light
	}


	// create empty textures

	// FULL res
	mIndirectLightResultBuffer_compute.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// HALF 
	mIndirectLightResultBuffer_compute.push_back(createEmpty2DTexture(width/2, height/2, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// QUARTER
	mIndirectLightResultBuffer_compute.push_back(createEmpty2DTexture(width/4, height/4, GL_RGBA16F, GL_RGBA, GL_FLOAT, GL_LINEAR, GL_LINEAR));

	// buffer for bounce ray hit positions
	mHitBuffer_compute.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_compute, GL_RGBA16F, mNumRays_compute)); 
	mHitBuffer_compute.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_compute, GL_RGBA16F, mNumRays_compute));
	mHitBuffer_compute.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_compute, GL_RGBA16F, mNumRays_compute));

	// direct occlusion
	mIntermediateBuffer_compute.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_compute, GL_RGBA16F, mNumRays_compute));
	mIntermediateBuffer_compute.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_compute, GL_RGBA16F, mNumRays_compute));
	mIntermediateBuffer_compute.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_compute, GL_RGBA16F, mNumRays_compute));


	mWorldRaysBuffer_compute.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_compute, GL_RGBA16F, mNumRays_compute)); 
	mWorldRaysBuffer_compute.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_compute, GL_RGBA16F, mNumRays_compute));
	mWorldRaysBuffer_compute.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_compute, GL_RGBA16F, mNumRays_compute));

	mSpotMapLookUpResult_compute.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_compute, GL_RGBA16F, mNumRays_compute)); 
	mSpotMapLookUpResult_compute.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_compute, GL_RGBA16F, mNumRays_compute));
	mSpotMapLookUpResult_compute.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_compute, GL_RGBA16F, mNumRays_compute));


	mBufferWidth_compute.clear();
	mBufferWidth_compute.push_back(width);
	mBufferWidth_compute.push_back(width/2);
	mBufferWidth_compute.push_back(width/4);
	mBufferHeight_compute.clear();
	mBufferHeight_compute.push_back(height);
	mBufferHeight_compute.push_back(height/2);
	mBufferHeight_compute.push_back(height/4);

	// fbo
	glGenFramebuffers(1, &fboIndirectLight_compute);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_compute);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_compute.at(mCurrentBufferSize_compute), 0); // indirect light
	
	// debug
	// error checking
	fprintf(gpFile, "[FBO Status] Indirect Light: %s\n", checkFramebufferStatus().c_str());
	
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid createRandom2DTexture_compute(GLvoid)
{
   if(glIsTexture(mTexRand2D_compute))
      glDeleteTextures(1, &mTexRand2D_compute);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize_compute;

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
	mTexRand2D_compute = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

GLvoid createSamplingSequence_compute(GLvoid)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence_compute[j][i] = 0; 
		}

	if(mHammersleySequence2D_compute) delete[] mHammersleySequence2D_compute; 
	mHammersleySequence2D_compute = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D_compute, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence_compute[j][i]   = mHammersleySequence2D_compute[i/2].x;
			mSamplingSequence_compute[j][i+1] = mHammersleySequence2D_compute[i/2].y;
		}
	}
}

GLint PrepareIndirectLightPipeline_compute(GLvoid)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor_compute   = 10.0;
	mNumRays_compute                    = 5;
	mDistanceThresholdScale_compute     = 1.0;
	normalCheckForLightLookup_compute   = true;
	mRandomPatternSize_compute          = 16;
	mMaxMipmapLevel_compute				= computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale_compute   = 0.6f;
	mVoxelOffsetNormalScale_compute     = 0.8f;
	mRadius_compute                     = 2.0;
	mNumSteps_compute                   = 52;
	mSpread_compute                     = 1.0;
	mUseRandomRays_compute              = true;
	mOcclusionStrength_compute          = 1.0;
	mEnvMapBrightness_compute           = 5.0;

	sampleContrib_compute				= 0.0;
	voxelDiagonal_compute				= 0.0;

	create2DBitmaskXORRays();

	createRandom2DTexture_compute();

	createSamplingSequence_compute();

    // shader program
    if (createIndirectLightShaderProgram_compute() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Compute Shader Program Failed. Exitting Now...\n");
		return -1;     
    }
	
    // buffers

    // fbo
    createIndirectLightFBO_compute(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly(int currentray)
{
	glUseProgram(pSpotLookupFs_compute);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glBindImageTexture(0, mHitBuffer_compute.at(mCurrentBufferSize_compute), 0, GL_FALSE, currentray, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize_compute));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookupFs_compute, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookupFs_compute, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookupFs_compute, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookupFs_compute, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookupFs_compute, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookupFs_compute, sampleContrib_compute);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookupFs_compute, mDistanceThresholdScale_compute); 

		glUniform3fv(spotDirectionUniform_pSpotLookupFs_compute, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonal_computeUniform_pSpotLookupFs_compute, voxelDiagonal_compute); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookupFs_compute, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookupFs_compute, normalCheckForLightLookup_compute);

		glUniform1i(currentRayUniform_pSpotLookupFs_compute, currentray);


		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);
}

GLvoid prepareIndirectLight_compute(GLvoid)
{
	// code


   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal_compute = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal_compute << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib_compute = mIndirectLightScaleFactor_compute / mNumRays_compute;

	
	glViewport(0, 0, mBufferWidth_compute.at(mCurrentBufferSize_compute), mBufferHeight_compute.at(mCurrentBufferSize_compute));

	glClearColor(0, 0, 0, 0);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glDisable(GL_DEPTH_TEST);


	// intersection

	TimerQueryBeginQuery(INTERSECT_QUERY_COMPUTE);

      	//  (intersection shader sets P.z = 100 if no hit )

		glUseProgram(pIntersectMipmap_compute);

		glBindImageTexture(0, mGBuffer.at(mCurrentBufferSize_compute).at(POSITION), 0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA16F);
		
		glBindImageTexture(1, mGBuffer.at(mCurrentBufferSize_compute).at(NORMAL),   0, GL_FALSE, 0, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap_compute, 5);

		glActiveTexture(GL_TEXTURE6);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap_compute, 6);

		glActiveTexture(GL_TEXTURE7);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap_compute, 7);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap_compute, mMaxMipmapLevel_compute);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_compute, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap_compute, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonal_computeUniform_pIntersectMipmap_compute, voxelDiagonal_compute);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap_compute, mVoxelOffsetCosThetaScale_compute);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap_compute, mVoxelOffsetNormalScale_compute);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap_compute, mNumRays_compute, mSamplingSequence_compute[mNumRays_compute-1]);

		glUniform1f(radiusUniform_pIntersectMipmap_compute, mRadius_compute);

		glUniform1i(stepsUniform_pIntersectMipmap_compute, mNumSteps_compute);

		glUniform1f(spreadUniform_pIntersectMipmap_compute, mSpread_compute);

		glUniform1f(useRandRayUniform_pIntersectMipmap_compute, mUseRandomRays_compute);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap_compute, 	mOcclusionStrength_compute);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap_compute, 	mEnvMapBrightness_compute);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap_compute, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap_compute, 1.0 / mNumRays_compute);

		glUniform1i(randTexSizeUniform_pIntersectMipmap_compute, mRandomPatternSize_compute);

		glActiveTexture(GL_TEXTURE8);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D_compute);
		glUniform1i(randTexUniform_pIntersectMipmap_compute, 8);
		

		glBindImageTexture(2, mHitBuffer_compute.at(mCurrentBufferSize_compute),          0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);
		
		glBindImageTexture(3, mIntermediateBuffer_compute.at(mCurrentBufferSize_compute), 0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);

		glBindImageTexture(4, mWorldRaysBuffer_compute.at(mCurrentBufferSize_compute),    0, GL_TRUE, 0, GL_READ_ONLY, GL_RGBA16F);


		glDispatchCompute(WindowWidth/8, WindowHeight/8, mNumRays_compute);

		//glMemoryBarrier(GL_ALL_BARRIER_BITS);
		
		// hit positions for current ray are now in mHitBuffer_compute
		// and directional occlusion value is accumulated in intermediate buffer 0

	TimerQueryEndQuery(INTERSECT_QUERY_COMPUTE);


	// spot map lookup

	// render to fbo indirect light

	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_compute);

	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	glClear(GL_COLOR_BUFFER_BIT);

	glBlendFunc(GL_ONE, GL_ONE);
	glEnable(GL_BLEND);

	TimerQueryBeginQuery(SPOT_LOOK_UP_QUERY_COMPUTE);

		for(unsigned int i = 0; i < mNumRays_compute; i++)
		{  
			// bounce light:
			if(mIndirectLightScaleFactor_compute > 0.0001f)
			{
				spotLookupDrawOnly(i);
			}
		}

	TimerQueryEndQuery(SPOT_LOOK_UP_QUERY_COMPUTE);
	


	// clamp to zero

	TimerQueryBeginQuery(CLAMP_TO_ZERO_QUERY_COMPUTE);

		for (unsigned int i = 0; i < mNumRays_compute; i++)
		{
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			// add directional occlusion component to indirect light buffer (is bound)
			// while clamping the RGB value to a minimal value of zero

			glUseProgram(pClampToZero_compute); // uses program

			// read from mIntermediateBuffer_compute 
			// (holds directional occlusion which has potential negative values 
			//  if high occlusion strength is set)
			glBindImageTexture(0, mIntermediateBuffer_compute.at(mCurrentBufferSize_compute), 0, GL_FALSE, i, GL_READ_ONLY, GL_RGBA16F);	

			glUniform1i(currentRayUniform_pClampToZero_compute, i);

			glBindVertexArray(vao_quad);
			glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
			glBindVertexArray(0);
			
		}
    
	TimerQueryEndQuery(CLAMP_TO_ZERO_QUERY_COMPUTE);
	


   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

GLvoid resizeIndirectLight_compute(GLint width, GLint height)
{
	createIndirectLightFBO_compute(width, height);

	prepareIndirectLight_compute();
}

GLvoid setBufferSize(BufferSize size, GLint width, GLint height)
{
	/*if (size != mCurrentBufferSize_compute)
	{
		mCurrentBufferSize_compute = size;

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_compute);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_compute.at(mCurrentBufferSize_compute), 0);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	prepareIndirectLight_compute();*/

	mCurrentBufferSize_compute = size;

	createIndirectLightFBO_compute(width, height);

	prepareIndirectLight_compute();
}

GLvoid deleteIndirectLight_compute(GLvoid)
{
	if (fboIndirectLight_compute)
	{
		glDeleteFramebuffers(1, &fboIndirectLight_compute);
		fboIndirectLight_compute = 0;
	}
	
	if (fboWorldRays_compute)
	{
		glDeleteFramebuffers(1, &fboWorldRays_compute);
		fboWorldRays_compute = 0;
	}

	if (mTexRand2D_compute)
	{
		glDeleteTextures(1, &mTexRand2D_compute);
		mTexRand2D_compute = 0;
	}

	if (pIntersectMipmap_compute)
	{
		glDeleteProgram(pIntersectMipmap_compute);
		pIntersectMipmap_compute = 0;
	} 

	if (pSpotLookupFs_compute)
	{
		glDeleteProgram(pSpotLookupFs_compute);
		pSpotLookupFs_compute = 0;
	}
	
	if (pClampToZero_compute)
	{
		glDeleteProgram(pClampToZero_compute);
		pClampToZero_compute = 0;
	}
}	

GLuint getIndirectLightResult_compute(GLvoid) { return mIndirectLightResultBuffer_compute.at(mCurrentBufferSize_compute); }
GLint  getCurrentBufferWidth_compute(GLvoid)  { return mBufferWidth_compute.at(mCurrentBufferSize_compute); }
GLint  getCurrentBufferHeight_compute(GLvoid) { return mBufferHeight_compute.at(mCurrentBufferSize_compute); }

GLuint isIndirectLightBufferFilled_compute(GLvoid) { return mIndirectLightResultBuffer_compute.size(); }

#endif
