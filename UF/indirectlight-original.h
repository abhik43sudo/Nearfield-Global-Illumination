#ifndef INDIRECT_ORIGINAL_H
#define INDIRECT_ORIGINAL_H

// Itersection Test

GLuint pIntersectMipmap_original;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint positionBufferUniform_pIntersectMipmap_original;
GLuint normalBufferUniform_pIntersectMipmap_original;
GLuint envMapUniform_pIntersectMipmap_original;
GLuint voxelTextureUniform_pIntersectMipmap_original;
GLuint bitmaskXORRaysUniform_pIntersectMipmap_original;
GLuint maxMipMapLevelUniform_pIntersectMipmap_original;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original;
GLuint voxelizingDirectionUniform_pIntersectMipmap_original;
GLuint voxelDiagonalUniform_pIntersectMipmap_original;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap_original;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap_original;
GLuint samplingSequenceUniform_pIntersectMipmap_original;
GLuint currentRayUniform_pIntersectMipmap_original;
GLuint radiusUniform_pIntersectMipmap_original;
GLuint stepsUniform_pIntersectMipmap_original;
GLuint spreadUniform_pIntersectMipmap_original;
GLuint useRandRayUniform_pIntersectMipmap_original;
GLuint occlusionStrengthUniform_pIntersectMipmap_original;
GLuint envMapBrightnessUniform_pIntersectMipmap_original;
GLuint lightRotationAngleUniform_pIntersectMipmap_original;
GLuint invRaysUniform_pIntersectMipmap_original;
GLuint randTexSizeUniform_pIntersectMipmap_original;
GLuint randTexUniform_pIntersectMipmap_original;



// Reflective Shadow Maps
GLuint pSpotLookup_original;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookup_original;
GLuint hitRayOriginBufferUniform_pSpotLookup_original;
GLuint positionSpotMapUniform_pSpotLookup_original;
GLuint colorSpotMapUniform_pSpotLookup_original;
GLuint normalSpotMapUniform_pSpotLookup_original;
GLuint voxelDiagonalUniform_pSpotLookup_original;
GLuint distanceThresholdScaleUniform_pSpotLookup_original;
GLuint samplerContribUniform_pSpotLookup_original;
GLuint normalCheckUniform_pSpotLookup_original;
GLuint currentRayUniform_pSpotLookup_original;
GLuint mapLookupMatrixUniform_pSpotLookup_original;
GLuint spotDirectionUniform_pSpotLookup_original;
GLuint pixelSide_zNearUniform_pSpotLookup_original;

std::vector<GLuint> mIndirectLightResultBuffer_original;
std::vector<GLuint> mIntermediateBuffer_original;
std::vector<GLuint> mHitBuffer_original; 
std::vector<GLuint> mDirectOcclusion_original;

BufferSize mCurrentBufferSize_original; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth_original;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight_original; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight_original;

GLuint mTexRand2D_original; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D_original; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero_original;
GLuint samplerTexUniform_pClampToZero_original;

float sampleContrib_original;
float voxelDiagonal_original;

GLfloat   mIndirectLightScaleFactor_original;  	//scales brightness
GLint     mNumRays_original;
GLfloat   mDistanceThresholdScale_original;  	// Offsets for voxel intersection
bool      normalCheckForLightLookup_original;
GLint     mRandomPatternSize_original;   		// random texture
GLint 	  mMaxMipmapLevel_original;
GLfloat   mVoxelOffsetCosThetaScale_original; 	// Offsets for voxel intersection
GLfloat   mVoxelOffsetNormalScale_original; 		// Offsets for voxel intersection
GLfloat   mSamplingSequence_original[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   mRadius_original;
GLint     mNumSteps_original;
GLfloat   mSpread_original;
bool      mUseRandomRays_original;
GLfloat   mOcclusionStrength_original;
GLfloat   mEnvMapBrightness_original;


GLint createIndirectLightShaderProgram_original(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;
	//GLuint cs = 0;

    // INTERSECTION TEST 

	vs = LoadShaders("./media/shaders/IntersectionTestMipmap-original.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/IntersectionTestMipmap-original.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pIntersectMipmap_original = glCreateProgram();

	glAttachShader(pIntersectMipmap_original, vs);
	glAttachShader(pIntersectMipmap_original, fs);
	
	glBindAttribLocation(pIntersectMipmap_original, AMC_ATTRIBUTE_POSITION, 	 "vPosition");
	glBindAttribLocation(pIntersectMipmap_original, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");

	glLinkProgram(pIntersectMipmap_original);

	glGetProgramiv(pIntersectMipmap_original, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap_original, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap_original, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Original : Intersection Test Mipmap Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap_original, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pIntersectMipmap_original, fs);
	glDeleteShader(fs);
	fs = 0;
    
    positionBufferUniform_pIntersectMipmap_original                  	= glGetUniformLocation(pIntersectMipmap_original, 		"positionBuffer");
    normalBufferUniform_pIntersectMipmap_original                    	= glGetUniformLocation(pIntersectMipmap_original, 		"normalBuffer");
	envMapUniform_pIntersectMipmap_original                          	= glGetUniformLocation(pIntersectMipmap_original, 		"envMap");
	voxelTextureUniform_pIntersectMipmap_original                    	= glGetUniformLocation(pIntersectMipmap_original, 		"voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap_original                  	= glGetUniformLocation(pIntersectMipmap_original, 		"bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap_original                  	= glGetUniformLocation(pIntersectMipmap_original, 		"maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original    	= glGetUniformLocation(pIntersectMipmap_original, 		"viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original = glGetUniformLocation(pIntersectMipmap_original, 		"inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap_original             	= glGetUniformLocation(pIntersectMipmap_original, 		"voxelizingDirection");
	voxelDiagonalUniform_pIntersectMipmap_original                   	= glGetUniformLocation(pIntersectMipmap_original, 		"voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap_original        	= glGetUniformLocation(pIntersectMipmap_original, 		"voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap_original          	= glGetUniformLocation(pIntersectMipmap_original, 		"voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap_original                	= glGetUniformLocation(pIntersectMipmap_original, 		"samplingSequence");
    currentRayUniform_pIntersectMipmap_original                      	= glGetUniformLocation(pIntersectMipmap_original,		"currentRay");
	radiusUniform_pIntersectMipmap_original                          	= glGetUniformLocation(pIntersectMipmap_original, 		"radius");
	stepsUniform_pIntersectMipmap_original                           	= glGetUniformLocation(pIntersectMipmap_original, 		"steps");
	spreadUniform_pIntersectMipmap_original                          	= glGetUniformLocation(pIntersectMipmap_original, 		"spread");
	useRandRayUniform_pIntersectMipmap_original                      	= glGetUniformLocation(pIntersectMipmap_original, 		"useRandRay");
	occlusionStrengthUniform_pIntersectMipmap_original               	= glGetUniformLocation(pIntersectMipmap_original, 		"occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap_original                	= glGetUniformLocation(pIntersectMipmap_original, 		"envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap_original             	= glGetUniformLocation(pIntersectMipmap_original, 		"lightRotationAngle");
	invRaysUniform_pIntersectMipmap_original                         	= glGetUniformLocation(pIntersectMipmap_original, 		"invRays");
	randTexSizeUniform_pIntersectMipmap_original						= glGetUniformLocation(pIntersectMipmap_original, 		"randTexSize");
	randTexUniform_pIntersectMipmap_original							= glGetUniformLocation(pIntersectMipmap_original, 		"randTex");

	// HIT POT SPOT LOOKUP

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/HitPointSpotLookup-original.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/HitPointSpotLookup-original.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookup_original = glCreateProgram();

	glAttachShader(pSpotLookup_original, vs);
	glAttachShader(pSpotLookup_original, fs);

	glBindAttribLocation(pSpotLookup_original, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookup_original, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookup_original);
	glGetProgramiv(pSpotLookup_original, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookup_original, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookup_original, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Original : Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookup_original, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookup_original, fs);
	glDeleteShader(fs);
	fs = 0;

    hitBufferUniform_pSpotLookup_original                = glGetUniformLocation(pSpotLookup_original, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookup_original       = glGetUniformLocation(pSpotLookup_original, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookup_original          = glGetUniformLocation(pSpotLookup_original, "positionSpotMap");
    normalSpotMapUniform_pSpotLookup_original            = glGetUniformLocation(pSpotLookup_original, "normalSpotMap");
	colorSpotMapUniform_pSpotLookup_original             = glGetUniformLocation(pSpotLookup_original, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookup_original          = glGetUniformLocation(pSpotLookup_original, "mapLookupMatrix");
	samplerContribUniform_pSpotLookup_original           = glGetUniformLocation(pSpotLookup_original, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookup_original   = glGetUniformLocation(pSpotLookup_original, "distanceThresholdScale");
	voxelDiagonalUniform_pSpotLookup_original            = glGetUniformLocation(pSpotLookup_original, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookup_original          = glGetUniformLocation(pSpotLookup_original, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookup_original            = glGetUniformLocation(pSpotLookup_original, "spotDirection");
    normalCheckUniform_pSpotLookup_original              = glGetUniformLocation(pSpotLookup_original, "normalCheck");
    
	//currentRayUniform_pSpotLookup_original				= glGetUniformLocation(pSpotLookup_original, "currentRay");

	
	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero-original.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero-original.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero_original = glCreateProgram();

	glAttachShader(pClampToZero_original, vs);
	glAttachShader(pClampToZero_original, fs);

	glBindAttribLocation(pClampToZero_original, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero_original, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero_original);
	glGetProgramiv(pClampToZero_original, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero_original, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero_original, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Original : Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero_original, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero_original, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero_original	= glGetUniformLocation(pClampToZero_original, "tex");

	mCurrentBufferSize_original = FULL;

    return 0;
}

GLvoid createIndirectLightFBO_original(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer_original.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer_original.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_original.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer_original.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_original.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer_original.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_original.at(QUARTER));
	}
	
	if (mHitBuffer_original.size() > 0)
	{
		if (glIsTexture(mHitBuffer_original.at(FULL)))
		glDeleteTextures(1, &mHitBuffer_original.at(FULL));

		if (glIsTexture(mHitBuffer_original.at(HALF)))
		glDeleteTextures(1, &mHitBuffer_original.at(HALF));

		if (glIsTexture(mHitBuffer_original.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer_original.at(QUARTER));
	}

	/*if (mDirectOcclusion_original.size() > 0)
	{
		if (glIsTexture(mDirectOcclusion_original.at(FULL)))
		glDeleteTextures(1, &mDirectOcclusion_original.at(FULL));

		if (glIsTexture(mDirectOcclusion_original.at(HALF)))
		glDeleteTextures(1, &mDirectOcclusion_original.at(HALF));

		if (glIsTexture(mDirectOcclusion_original.at(QUARTER)))
		glDeleteTextures(1, &mDirectOcclusion_original.at(QUARTER));
	}*/

	if (mIntermediateBuffer_original.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer_original.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer_original.at(FULL));
		
		if (glIsTexture(mIntermediateBuffer_original.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer_original.at(HALF));

		if (glIsTexture(mIntermediateBuffer_original.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer_original.at(QUARTER));
	}

	if (fboIndirectLight_original)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_original);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0); // indirect light
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0); // hit buffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, 0, 0); // intermediate buffer
	
	}

	// create empty textures

	// FULL res
	mIndirectLightResultBuffer_original.push_back(createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// HALF 
	mIndirectLightResultBuffer_original.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// QUARTER
	mIndirectLightResultBuffer_original.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));


	// buffer for bounce ray hit positions
	mHitBuffer_original.push_back(createEmpty2DTexture(width,   height,   GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));
	mHitBuffer_original.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));
	mHitBuffer_original.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));


	// intermediate buffer
	mIntermediateBuffer_original.push_back(createEmpty2DTexture(width,   height,   GL_RGB16F, GL_RGB, GL_FLOAT));
	mIntermediateBuffer_original.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT));
	mIntermediateBuffer_original.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT));


	mBufferWidth_original.clear();
	mBufferWidth_original.push_back(width);
	mBufferWidth_original.push_back(width/2);
	mBufferWidth_original.push_back(width/4);
	mBufferHeight_original.clear();
	mBufferHeight_original.push_back(height);
	mBufferHeight_original.push_back(height/2);
	mBufferHeight_original.push_back(height/4);

	// fbo
	glGenFramebuffers(1, &fboIndirectLight_original);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_original);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_original.at(mCurrentBufferSize_original), 0); // indirect light
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mHitBuffer_original.at(mCurrentBufferSize_original), 0);				 // hit buffer
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, mIntermediateBuffer_original.at(mCurrentBufferSize_original), 0);		 // intermediate buffer
	
	glDrawBuffer(GL_COLOR_ATTACHMENT0);

	// debug
	// error checking
	//fprintf(gpFile, "[FBO Status] Indirect Light: %s\n", checkFramebufferStatus().c_str());
	
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid createRandom2DTexture_original(GLvoid)
{
   if(glIsTexture(mTexRand2D_original))
      glDeleteTextures(1, &mTexRand2D_original);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize_original;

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
	mTexRand2D_original = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

GLvoid createSamplingSequence_original(GLvoid)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence_original[j][i] = 0; 
		}

	if(mHammersleySequence2D_original) delete[] mHammersleySequence2D_original; 
	mHammersleySequence2D_original = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D_original, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence_original[j][i]   = mHammersleySequence2D_original[i/2].x;
			mSamplingSequence_original[j][i+1] = mHammersleySequence2D_original[i/2].y;
		}
	}
}

GLint PrepareIndirectLightPipeline_original(GLvoid)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor_original   = 10.0;
	mNumRays_original                    = 1;
	mDistanceThresholdScale_original     = 1.0;
	normalCheckForLightLookup_original   = true;
	mRandomPatternSize_original          = 16;
	mMaxMipmapLevel_original			 = computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale_original   = 0.6f;
	mVoxelOffsetNormalScale_original     = 0.8f;
	mRadius_original                     = 10.0;
	mNumSteps_original                   = 22;
	mSpread_original                     = 1.0;
	mUseRandomRays_original              = true;
	mOcclusionStrength_original          = 1.0;
	mEnvMapBrightness_original           = 5.0;

	sampleContrib_original				= 0.0;
	voxelDiagonal_original				= 0.0;

	//create2DBitmaskXORRays(); /// created in indirectlight.h

	createRandom2DTexture_original();

	createSamplingSequence_original();

    // shader program
    if (createIndirectLightShaderProgram_original() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Shader Program Failed. Exitting Now...\n");
		return -1;     
    }

    // buffers

    // fbo
    createIndirectLightFBO_original(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly_original(void)
{
	TimerQueryBeginQuery(SPOT_LOOK_UP_QUERY_ORIGINAL);

	glUseProgram(pSpotLookup_original);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mHitBuffer_original.at(mCurrentBufferSize_original));
		glUniform1i(hitBufferUniform_pSpotLookup_original, 0);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize_original));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookup_original, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookup_original, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookup_original, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookup_original, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookup_original, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookup_original, sampleContrib_original);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookup_original, mDistanceThresholdScale_original); 

		glUniform3fv(spotDirectionUniform_pSpotLookup_original, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonalUniform_pSpotLookup_original, voxelDiagonal_original); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookup_original, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookup_original, normalCheckForLightLookup_original);

		//glUniform1i(currentRayUniform_pSpotLookup_original, currentRay);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);

	TimerQueryEndQuery(SPOT_LOOK_UP_QUERY_ORIGINAL);
}

GLvoid prepareIndirectLight_original(GLvoid)
{
	// code

   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal_original = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal_original << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib_original = mIndirectLightScaleFactor_original / mNumRays_original;



	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_original);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mHitBuffer_original.at(mCurrentBufferSize_original), 0);                                                                                                                                     


	glViewport(0, 0, mBufferWidth_original.at(mCurrentBufferSize_original), mBufferHeight_original.at(mCurrentBufferSize_original));

	glDrawBuffer(GL_COLOR_ATTACHMENT4); // intermediate buffer
	glClearColor(0, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT);
	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light
	glClear(GL_COLOR_BUFFER_BIT);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBlendFunc(GL_ONE, GL_ONE); // ADD
	glEnable(GL_BLEND);

	glDisable(GL_DEPTH_TEST);

	TimerQueryBeginQuery(INTERSECT_QUERY_ORIGINAL);

	for(int i = 0; i < mNumRays_original; i++)
	{
		glDrawBuffer(GL_COLOR_ATTACHMENT1); // hit buffer
		glClear(GL_COLOR_BUFFER_BIT); // clear hit buffer to zero (because of accumulation)
		glDrawBuffers(2, buffers14); // hitPos, doContrib

       	if(glCheckFramebufferStatusEXT(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
		{
			fprintf(gpFile, "  <>   [FBO Status] computeVGIWithMipmapTest : %s\n", checkFramebufferStatus().c_str());
			return;
		}

      	//  (intersection shader sets P.z = 100 if no hit )

		glUseProgram(pIntersectMipmap_original);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(POSITION));
		glUniform1i(positionBufferUniform_pIntersectMipmap_original, 0);		

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(NORMAL));
		glUniform1i(normalBufferUniform_pIntersectMipmap_original, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap_original, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D_original);
		glUniform1i(randTexUniform_pIntersectMipmap_original, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap_original, 4);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap_original, 5);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap_original, mMaxMipmapLevel_original);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_original, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap_original, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonalUniform_pIntersectMipmap_original, voxelDiagonal_original);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap_original, mVoxelOffsetCosThetaScale_original);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap_original, mVoxelOffsetNormalScale_original);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap_original, mNumRays_original, mSamplingSequence_original[mNumRays_original-1]);

		glUniform1i(currentRayUniform_pIntersectMipmap_original, i);

		glUniform1f(radiusUniform_pIntersectMipmap_original, mRadius_original);

		glUniform1i(stepsUniform_pIntersectMipmap_original, mNumSteps_original);

		glUniform1f(spreadUniform_pIntersectMipmap_original, mSpread_original);

		glUniform1f(useRandRayUniform_pIntersectMipmap_original, mUseRandomRays_original);

		glUniform1i(randTexSizeUniform_pIntersectMipmap_original, mRandomPatternSize_original);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap_original, 	mOcclusionStrength_original);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap_original, 	mEnvMapBrightness_original);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap_original, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap_original, 1.0 / mNumRays_original);


		
		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	
		// hit positions for current ray are now in mHitBuffer_original
		// and directional occlusion value is accumulated in intermediate buffer 0

		// bounce light:
		if(mIndirectLightScaleFactor_original > 0.0001f)
		{
			// write to indirect light, read from hit buffer
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			spotLookupDrawOnly_original();
		}
	}
    
	TimerQueryEndQuery(INTERSECT_QUERY_ORIGINAL);

	// hit positions for current ray are now in mHitBuffer_original
	// and directional occlusion value is accumulated in intermediate buffer 0

   	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

	// add directional occlusion component to indirect light buffer (is bound)
	// while clamping the RGB value to a minimal value of zero

	TimerQueryBeginQuery(CLAMP_TO_ZERO_QUERY_ORIGINAL);

   	glUseProgram(pClampToZero_original); // uses program

	// read from mIntermediateBuffer_original 
	// (holds directional occlusion which has potential negative values 
	//  if high occlusion strength is set)
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mIntermediateBuffer_original.at(mCurrentBufferSize_original));
	
   	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
      
	TimerQueryEndQuery(CLAMP_TO_ZERO_QUERY_ORIGINAL);
	
   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

GLvoid resizeIndirectLight_original(GLint width, GLint height)
{
	createIndirectLightFBO_original(width, height);

	prepareIndirectLight_original();
}

/*
GLvoid setBufferSize(BufferSize size, GLint width, GLint height)
{
	/*if (size != mCurrentBufferSize_original)
	{
		mCurrentBufferSize_original = size;

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_original);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_original.at(mCurrentBufferSize_original), 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, mIntermediateBuffer_original.at(mCurrentBufferSize_original), 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	prepareIndirectLight_original();*/

	/*mCurrentBufferSize_original = size;

	createIndirectLightFBO_original(width, height);

	prepareIndirectLight_original();
}
*/

GLvoid deleteIndirectLight_original(GLvoid)
{
	if (fboIndirectLight_original)
	{
		glDeleteFramebuffers(1, &fboIndirectLight_original);
		fboIndirectLight_original = 0;
	}
	
	if (mTexRand2D_original)
	{
		glDeleteTextures(1, &mTexRand2D_original);
		mTexRand2D_original = 0;
	}

	if (pIntersectMipmap_original)
	{
		glDeleteProgram(pIntersectMipmap_original);
		pIntersectMipmap_original = 0;
	} 

	if (pSpotLookup_original)
	{
		glDeleteProgram(pSpotLookup_original);
		pSpotLookup_original = 0;
	}

	if (pClampToZero_original)
	{
		glDeleteProgram(pClampToZero_original);
		pClampToZero_original = 0;
	}
}	

GLuint getIndirectLightResult_original(GLvoid) { return mIndirectLightResultBuffer_original.at(mCurrentBufferSize_original); }
GLint  getCurrentBufferWidth_original(GLvoid)  { return mBufferWidth_original.at(mCurrentBufferSize_original); }
GLint  getCurrentBufferHeight_original(GLvoid) { return mBufferHeight_original.at(mCurrentBufferSize_original); }

GLuint isIndirectLightBufferFilled_original(GLvoid) { return mIndirectLightResultBuffer_original.size(); }

#endif