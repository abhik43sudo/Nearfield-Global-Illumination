#ifndef INDIRECT_V20_20_H
#define INDIRECT_V20_20_H

// Itersection Test

GLuint pIntersectMipmap_v20_20;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint positionBufferUniform_pIntersectMipmap_v20_20;
GLuint normalBufferUniform_pIntersectMipmap_v20_20;
GLuint envMapUniform_pIntersectMipmap_v20_20;
GLuint voxelTextureUniform_pIntersectMipmap_v20_20;
GLuint bitmaskXORRaysUniform_pIntersectMipmap_v20_20;
GLuint maxMipMapLevelUniform_pIntersectMipmap_v20_20;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20;
GLuint voxelizingDirectionUniform_pIntersectMipmap_v20_20;
GLuint voxelDiagonal_v20_20Uniform_pIntersectMipmap_v20_20;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_20;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_20;
GLuint samplingSequenceUniform_pIntersectMipmap_v20_20;
GLuint currentRayUniform_pIntersectMipmap_v20_20;
GLuint radiusUniform_pIntersectMipmap_v20_20;
GLuint stepsUniform_pIntersectMipmap_v20_20;
GLuint spreadUniform_pIntersectMipmap_v20_20;
GLuint useRandRayUniform_pIntersectMipmap_v20_20;
GLuint occlusionStrengthUniform_pIntersectMipmap_v20_20;
GLuint envMapBrightnessUniform_pIntersectMipmap_v20_20;
GLuint lightRotationAngleUniform_pIntersectMipmap_v20_20;
GLuint invRaysUniform_pIntersectMipmap_v20_20;
GLuint randTexSizeUniform_pIntersectMipmap_v20_20;
GLuint randTexUniform_pIntersectMipmap_v20_20;

GLuint dEpsUniform_pIntersectMipmap_v20_20;
GLuint worldPosCameraUniform_pIntersectMipmap_v20_20;


// Reflective Shadow Maps
GLuint pSpotLookup_v20_20;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookup_v20_20;
GLuint hitRayOriginBufferUniform_pSpotLookup_v20_20;
GLuint positionSpotMapUniform_pSpotLookup_v20_20;
GLuint colorSpotMapUniform_pSpotLookup_v20_20;
GLuint normalSpotMapUniform_pSpotLookup_v20_20;
GLuint voxelDiagonal_v20_20Uniform_pSpotLookup_v20_20;
GLuint distanceThresholdScaleUniform_pSpotLookup_v20_20;
GLuint samplerContribUniform_pSpotLookup_v20_20;
GLuint normalCheckUniform_pSpotLookup_v20_20;
GLuint currentRayUniform_pSpotLookup_v20_20;

GLuint mapLookupMatrixUniform_pSpotLookup_v20_20;
GLuint spotDirectionUniform_pSpotLookup_v20_20;
GLuint pixelSide_zNearUniform_pSpotLookup_v20_20;

std::vector<GLuint> mIndirectLightResultBuffer_v20_20;
std::vector<GLuint> mIntermediateBuffer_v20_20;
std::vector<GLuint> mHitBuffer_v20_20; 

BufferSize mCurrentBufferSize_v20_20; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth_v20_20;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight_v20_20; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight_v20_20;

GLuint fboHitAndDirOcclusion_v20_20;

GLuint mTexRand2D_v20_20; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D_v20_20; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero_v20_20;
GLuint samplerTexUniform_pClampToZero_v20_20;
GLuint currentRayUniform_pClampToZero_v20_20;

float sampleContrib_v20_20;
float voxelDiagonal_v20_20;


GLfloat   mIndirectLightScaleFactor_v20_20;  	//scales brightness
GLint     mNumRays_v20_20;
GLfloat   mDistanceThresholdScale_v20_20;  	// Offsets for voxel intersection
bool      normalCheckForLightLookup_v20_20;
GLint     mRandomPatternSize_v20_20;   		// random texture
GLint 	  mMaxMipmapLevel_v20_20;
GLfloat   mVoxelOffsetCosThetaScale_v20_20; 	// Offsets for voxel intersection
GLfloat   mVoxelOffsetNormalScale_v20_20; 		// Offsets for voxel intersection
GLfloat   mSamplingSequence_v20_20[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   mRadius_v20_20;
GLint     mNumSteps_v20_20;
GLfloat   mSpread_v20_20;
bool      mUseRandomRays_v20_20;
GLfloat   mOcclusionStrength_v20_20;
GLfloat   mEnvMapBrightness_v20_20;


GLint createIndirectLightShaderProgram_v20_20(void)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;


    // INTERSECTION TEST 

	vs = LoadShaders("./media/shaders/IntersectionTestMipmap_v20_20.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/IntersectionTestMipmap_v20_20.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pIntersectMipmap_v20_20 = glCreateProgram();

	glAttachShader(pIntersectMipmap_v20_20, vs);
	glAttachShader(pIntersectMipmap_v20_20, fs);
	
	glBindAttribLocation(pIntersectMipmap_v20_20, AMC_ATTRIBUTE_POSITION, 	 "vPosition");
	glBindAttribLocation(pIntersectMipmap_v20_20, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");

	glLinkProgram(pIntersectMipmap_v20_20);

	glGetProgramiv(pIntersectMipmap_v20_20, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap_v20_20, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap_v20_20, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Intersection Test Mipmap Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap_v20_20, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pIntersectMipmap_v20_20, fs);
	glDeleteShader(fs);
	fs = 0;
    
    positionBufferUniform_pIntersectMipmap_v20_20                  	= glGetUniformLocation(pIntersectMipmap_v20_20, "positionBuffer");
    normalBufferUniform_pIntersectMipmap_v20_20                    	= glGetUniformLocation(pIntersectMipmap_v20_20, "normalBuffer");
	envMapUniform_pIntersectMipmap_v20_20                          	= glGetUniformLocation(pIntersectMipmap_v20_20, "envMap");
	voxelTextureUniform_pIntersectMipmap_v20_20                    	= glGetUniformLocation(pIntersectMipmap_v20_20, "voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap_v20_20                  	= glGetUniformLocation(pIntersectMipmap_v20_20, "bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap_v20_20                  	= glGetUniformLocation(pIntersectMipmap_v20_20, "maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20    	= glGetUniformLocation(pIntersectMipmap_v20_20, "viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20 = glGetUniformLocation(pIntersectMipmap_v20_20, "inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap_v20_20             	= glGetUniformLocation(pIntersectMipmap_v20_20, "voxelizingDirection");
	voxelDiagonal_v20_20Uniform_pIntersectMipmap_v20_20                = glGetUniformLocation(pIntersectMipmap_v20_20, "voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_20        	= glGetUniformLocation(pIntersectMipmap_v20_20, "voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_20          	= glGetUniformLocation(pIntersectMipmap_v20_20, "voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap_v20_20                	= glGetUniformLocation(pIntersectMipmap_v20_20, "samplingSequence");
    currentRayUniform_pIntersectMipmap_v20_20                      	= glGetUniformLocation(pIntersectMipmap_v20_20, "currentRay");
	radiusUniform_pIntersectMipmap_v20_20                          	= glGetUniformLocation(pIntersectMipmap_v20_20, "radius");
	stepsUniform_pIntersectMipmap_v20_20                           	= glGetUniformLocation(pIntersectMipmap_v20_20, "steps");
	spreadUniform_pIntersectMipmap_v20_20                          	= glGetUniformLocation(pIntersectMipmap_v20_20, "spread");
	useRandRayUniform_pIntersectMipmap_v20_20                      	= glGetUniformLocation(pIntersectMipmap_v20_20, "useRandRay");
	occlusionStrengthUniform_pIntersectMipmap_v20_20               	= glGetUniformLocation(pIntersectMipmap_v20_20, "occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap_v20_20                	= glGetUniformLocation(pIntersectMipmap_v20_20, "envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap_v20_20             	 	= glGetUniformLocation(pIntersectMipmap_v20_20, "lightRotationAngle");
	invRaysUniform_pIntersectMipmap_v20_20                         	= glGetUniformLocation(pIntersectMipmap_v20_20, "invRays");
	randTexSizeUniform_pIntersectMipmap_v20_20						    = glGetUniformLocation(pIntersectMipmap_v20_20, "randTexSize");
	randTexUniform_pIntersectMipmap_v20_20								= glGetUniformLocation(pIntersectMipmap_v20_20, "randTex");

	// HIT POT SPOT LOOKUP

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/HitPointSpotLookup_v20_20.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/HitPointSpotLookup_v20_20.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookup_v20_20 = glCreateProgram();

	glAttachShader(pSpotLookup_v20_20, vs);
	glAttachShader(pSpotLookup_v20_20, fs);

	glBindAttribLocation(pSpotLookup_v20_20, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookup_v20_20, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookup_v20_20);
	glGetProgramiv(pSpotLookup_v20_20, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookup_v20_20, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookup_v20_20, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookup_v20_20, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookup_v20_20, fs);
	glDeleteShader(fs);
	fs = 0;

    hitBufferUniform_pSpotLookup_v20_20                = glGetUniformLocation(pSpotLookup_v20_20, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookup_v20_20       = glGetUniformLocation(pSpotLookup_v20_20, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookup_v20_20          = glGetUniformLocation(pSpotLookup_v20_20, "positionSpotMap");
    normalSpotMapUniform_pSpotLookup_v20_20            = glGetUniformLocation(pSpotLookup_v20_20, "normalSpotMap");
	colorSpotMapUniform_pSpotLookup_v20_20             = glGetUniformLocation(pSpotLookup_v20_20, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookup_v20_20          = glGetUniformLocation(pSpotLookup_v20_20, "mapLookupMatrix");
	samplerContribUniform_pSpotLookup_v20_20           = glGetUniformLocation(pSpotLookup_v20_20, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookup_v20_20   = glGetUniformLocation(pSpotLookup_v20_20, "distanceThresholdScale");
	voxelDiagonal_v20_20Uniform_pSpotLookup_v20_20     = glGetUniformLocation(pSpotLookup_v20_20, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookup_v20_20          = glGetUniformLocation(pSpotLookup_v20_20, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookup_v20_20            = glGetUniformLocation(pSpotLookup_v20_20, "spotDirection");
    normalCheckUniform_pSpotLookup_v20_20              = glGetUniformLocation(pSpotLookup_v20_20, "normalCheck");
    
	currentRayUniform_pSpotLookup_v20_20			   = glGetUniformLocation(pSpotLookup_v20_20, "currentRay");

	
	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero_v20_20.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero_v20_20.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero_v20_20 = glCreateProgram();

	glAttachShader(pClampToZero_v20_20, vs);
	glAttachShader(pClampToZero_v20_20, fs);

	glBindAttribLocation(pClampToZero_v20_20, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero_v20_20, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero_v20_20);
	glGetProgramiv(pClampToZero_v20_20, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero_v20_20, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero_v20_20, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero_v20_20, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero_v20_20, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero_v20_20	= glGetUniformLocation(pClampToZero_v20_20, "tex");
	currentRayUniform_pClampToZero_v20_20	= glGetUniformLocation(pClampToZero_v20_20, "currentRay");

	mCurrentBufferSize_v20_20 = FULL;

    return 0;
}

void createIndirectLightFBO_v20_20(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer_v20_20.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer_v20_20.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_20.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer_v20_20.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_20.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer_v20_20.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_20.at(QUARTER));
	}
	
	if (mHitBuffer_v20_20.size() > 0)
	{
		if (glIsTexture(mHitBuffer_v20_20.at(FULL)))
		glDeleteTextures(1, &mHitBuffer_v20_20.at(FULL));

		if (glIsTexture(mHitBuffer_v20_20.at(HALF)))
		glDeleteTextures(1, &mHitBuffer_v20_20.at(HALF));

		if (glIsTexture(mHitBuffer_v20_20.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer_v20_20.at(QUARTER));
	}

	if (mIntermediateBuffer_v20_20.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer_v20_20.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_20.at(FULL));
		
		if (glIsTexture(mIntermediateBuffer_v20_20.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_20.at(HALF));

		if (glIsTexture(mIntermediateBuffer_v20_20.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_20.at(QUARTER));
	}

	if (fboIndirectLight_v20_20)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_20);

		glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0); // indirect light
	}

	if (fboHitAndDirOcclusion_v20_20)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_v20_20);

		glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0); // temporary texture
	}


	// create empty textures

	// indirect light
	mIndirectLightResultBuffer_v20_20.push_back(createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));      // FULL res 
	mIndirectLightResultBuffer_v20_20.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));  // HALF
	mIndirectLightResultBuffer_v20_20.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));  // QUARTER

	// buffer for bounce ray hit positions
	mHitBuffer_v20_20.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_v20_20, GL_RGBA16F, 1));
	mHitBuffer_v20_20.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_v20_20, GL_RGBA16F, 1));
	mHitBuffer_v20_20.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_v20_20, GL_RGBA16F, 1));

	// intermediate buffer
	mIntermediateBuffer_v20_20.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_v20_20, GL_RGBA16F, 1));
	mIntermediateBuffer_v20_20.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_v20_20, GL_RGBA16F, 1));
	mIntermediateBuffer_v20_20.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_v20_20, GL_RGBA16F, 1));


	mBufferWidth_v20_20.clear();
	mBufferWidth_v20_20.push_back(width);
	mBufferWidth_v20_20.push_back(width/2);
	mBufferWidth_v20_20.push_back(width/4);
	mBufferHeight_v20_20.clear();
	mBufferHeight_v20_20.push_back(height);
	mBufferHeight_v20_20.push_back(height/2);
	mBufferHeight_v20_20.push_back(height/4);

	

	// fbo indirect light
	
	glGenFramebuffers(1, &fboIndirectLight_v20_20);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_20);

	glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, mIndirectLightResultBuffer_v20_20.at(mCurrentBufferSize_v20_20), 0); // indirect light

	// debug
	// error checking
	fprintf(gpFile, "[FBO Status] Indirect Light : %s\n", checkFramebufferStatus().c_str());	

	glBindFramebuffer(GL_FRAMEBUFFER, 0);




	// fbo hit and direct occlusion

	glGenFramebuffers(1, &fboHitAndDirOcclusion_v20_20);
	glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_v20_20);
	
	// temorary empty texture to fillup color attchment
	GLuint temptex = createEmpty2DTexture(width, height, GL_RGB, GL_RGB, GL_FLOAT);

	// When we setup FBO there should be atleast one color attachment.
	// otherwise fbo will fail.
	// Try commenting following line of code.
	glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, temptex, 0);

	// debug
	// error checking
	fprintf(gpFile, "[FBO Status] Hit And Direction Occlusion : %s\n", checkFramebufferStatus().c_str());

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void createRandom2DTexture_v20_20(void)
{
   if(glIsTexture(mTexRand2D_v20_20))
      glDeleteTextures(1, &mTexRand2D_v20_20);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize_v20_20;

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
	mTexRand2D_v20_20 = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

void createSamplingSequence_v20_20(void)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence_v20_20[j][i] = 0; 
		}

	if(mHammersleySequence2D_v20_20) delete[] mHammersleySequence2D_v20_20; 
	mHammersleySequence2D_v20_20 = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D_v20_20, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence_v20_20[j][i]   = mHammersleySequence2D_v20_20[i/2].x;
			mSamplingSequence_v20_20[j][i+1] = mHammersleySequence2D_v20_20[i/2].y;
		}
	}
}


GLint PrepareIndirectLightPipeline_v20_20(void)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor_v20_20   	= 10.0;
	mNumRays_v20_20                    	= 16;
	mDistanceThresholdScale_v20_20     	= 1.0;
	normalCheckForLightLookup_v20_20   	= true;
	mRandomPatternSize_v20_20          	= 16;
	mMaxMipmapLevel_v20_20				= computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale_v20_20   	= 0.6f;
	mVoxelOffsetNormalScale_v20_20     	= 0.8f;
	mRadius_v20_20                     	= 2.0;
	mNumSteps_v20_20                   	= 52;
	mSpread_v20_20                     	= 1.0;
	mUseRandomRays_v20_20              	= true;
	mOcclusionStrength_v20_20          	= 1.0;
	mEnvMapBrightness_v20_20            = 5.0;

	sampleContrib_v20_20				= 0.0;
	voxelDiagonal_v20_20				= 0.0;

	//create2DBitmaskXORRays();

	createRandom2DTexture_v20_20();

	createSamplingSequence_v20_20();

    // shader program
    if (createIndirectLightShaderProgram_v20_20() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Shader Program Failed. Exitting Now...\n");
		return -1;     
    }

    // buffers

    // fbo
    createIndirectLightFBO_v20_20(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly_v20_20(int currentray)
{
	glUseProgram(pSpotLookup_v20_20);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glBindImageTexture(0, mHitBuffer_v20_20.at(mCurrentBufferSize_v20_20), 0, GL_FALSE, currentray, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize_v20_20));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookup_v20_20, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookup_v20_20, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookup_v20_20, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookup_v20_20, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookup_v20_20, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookup_v20_20, sampleContrib_v20_20);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookup_v20_20, mDistanceThresholdScale_v20_20); 

		glUniform3fv(spotDirectionUniform_pSpotLookup_v20_20, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonal_v20_20Uniform_pSpotLookup_v20_20, voxelDiagonal_v20_20); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookup_v20_20, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookup_v20_20, normalCheckForLightLookup_v20_20);

		glUniform1i(currentRayUniform_pSpotLookup_v20_20, currentray);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);
}

void prepareIndirectLight_v20_20(void)
{
	// code

   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal_v20_20 = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal_v20_20 << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib_v20_20 = mIndirectLightScaleFactor_v20_20 / mNumRays_v20_20;


	glClearColor(0, 0, 0, 0);


	// render to Hit And Direct Occlusion

	glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_v20_20);

	glViewport(0, 0, mBufferWidth_v20_20.at(mCurrentBufferSize_v20_20), mBufferHeight_v20_20.at(mCurrentBufferSize_v20_20));


   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glDisable(GL_DEPTH_TEST);


	//  (intersection shader sets P.z = 100 if no hit )

	glUseProgram(pIntersectMipmap_v20_20);

	// output will be in the following


	// Note - 4th parameter set to GL_TRUE - so 5th parameter will be ignored.

	glBindImageTexture(6, mHitBuffer_v20_20.at(mCurrentBufferSize_v20_20), 			0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);
		
	glBindImageTexture(7, mIntermediateBuffer_v20_20.at(mCurrentBufferSize_v20_20), 	0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);



	for (unsigned int i=0; i<mNumRays_v20_20; i++)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(POSITION));
		glUniform1i(positionBufferUniform_pIntersectMipmap_v20_20, 0);		

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(NORMAL));
		glUniform1i(normalBufferUniform_pIntersectMipmap_v20_20, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap_v20_20, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D_v20_20);
		glUniform1i(randTexUniform_pIntersectMipmap_v20_20, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap_v20_20, 4);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap_v20_20, 5);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap_v20_20, mMaxMipmapLevel_v20_20);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_20, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap_v20_20, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonal_v20_20Uniform_pIntersectMipmap_v20_20, voxelDiagonal_v20_20);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_20, mVoxelOffsetCosThetaScale_v20_20);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_20, mVoxelOffsetNormalScale_v20_20);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap_v20_20, mNumRays_v20_20, mSamplingSequence_v20_20[mNumRays_v20_20-1]);

		glUniform1i(currentRayUniform_pIntersectMipmap_v20_20, i); // current ray - for now testing for single ray only

		glUniform1f(radiusUniform_pIntersectMipmap_v20_20, mRadius_v20_20);

		glUniform1i(stepsUniform_pIntersectMipmap_v20_20, mNumSteps_v20_20);

		glUniform1f(spreadUniform_pIntersectMipmap_v20_20, mSpread_v20_20);

		glUniform1f(useRandRayUniform_pIntersectMipmap_v20_20, mUseRandomRays_v20_20);

		glUniform1i(randTexSizeUniform_pIntersectMipmap_v20_20, mRandomPatternSize_v20_20);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap_v20_20, 	mOcclusionStrength_v20_20);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap_v20_20, 	mEnvMapBrightness_v20_20);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap_v20_20, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap_v20_20, 1.0 / mNumRays_v20_20);

		
		// render geometry

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);

	}
	
	// hit positions for current ray are now in mHitBuffer_v20_20
	// and directional occlusion value is accumulated in intermediate buffer
	
	
	// render to indirect light

	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_20);

	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light
	glClear(GL_COLOR_BUFFER_BIT);

	glBlendFunc(GL_ONE, GL_ONE); // ADD
	glEnable(GL_BLEND);

	for(unsigned int i=0; i<mNumRays_v20_20; i++)
	{
		// bounce light:
		if(mIndirectLightScaleFactor_v20_20 > 0.0001f)
		{
			// write to indirect light, read from hit buffer
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			spotLookupDrawOnly_v20_20(i);
		}
	}
      
	// hit positions for current ray are now in mHitBuffer_v20_20
	// and directional occlusion value is accumulated in intermediate buffer 0

	for (unsigned int i=0; i<mNumRays_v20_20; i++)
	{
		glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

		// add directional occlusion component to indirect light buffer (is bound)
		// while clamping the RGB value to a minimal value of zero

		glUseProgram(pClampToZero_v20_20); // uses program

		// read from mIntermediateBuffer_v20_20 
		// (holds directional occlusion which has potential negative values 
		//  if high occlusion strength is set)
		glBindImageTexture(0, mIntermediateBuffer_v20_20.at(mCurrentBufferSize_v20_20), 0, GL_FALSE, i, GL_READ_ONLY, GL_RGBA16F);	

		glUniform1i(currentRayUniform_pClampToZero_v20_20, i);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
		
	}  

   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

void resizeIndirectLight_v20_20(GLint width, GLint height)
{
	createIndirectLightFBO_v20_20(width, height);

	prepareIndirectLight_v20_20();
}

void setBufferSize_v20_20(BufferSize size, GLint width, GLint height)
{
	// code

	mCurrentBufferSize_v20_20 = size;

	createIndirectLightFBO_v20_20(width, height);

	prepareIndirectLight_v20_20();
}

void deleteIndirectLight_v20_20(void)
{
	if (fboIndirectLight_v20_20)
	{
		glDeleteFramebuffers(1, &fboIndirectLight_v20_20);
		fboIndirectLight_v20_20 = 0;
	}
	
	if (fboHitAndDirOcclusion_v20_20)
	{
		glDeleteFramebuffers(1, &fboHitAndDirOcclusion_v20_20);
		fboHitAndDirOcclusion_v20_20 = 0;
	}

	if (mTexRand2D_v20_20)
	{
		glDeleteTextures(1, &mTexRand2D_v20_20);
		mTexRand2D_v20_20 = 0;
	}

	if (pIntersectMipmap_v20_20)
	{
		glDeleteProgram(pIntersectMipmap_v20_20);
		pIntersectMipmap_v20_20 = 0;
	} 

	if (pSpotLookup_v20_20)
	{
		glDeleteProgram(pSpotLookup_v20_20);
		pSpotLookup_v20_20 = 0;
	}

	if (pClampToZero_v20_20)
	{
		glDeleteProgram(pClampToZero_v20_20);
		pClampToZero_v20_20 = 0;
	}
}	


GLuint getIndirectLightResult_v20_20(void) { return mIndirectLightResultBuffer_v20_20.at(mCurrentBufferSize_v20_20); }
GLint  getCurrentBufferWidth_v20_20(void)  { return mBufferWidth_v20_20.at(mCurrentBufferSize_v20_20); }
GLint  getCurrentBufferHeight_v20_20(void) { return mBufferHeight_v20_20.at(mCurrentBufferSize_v20_20); }

GLuint isIndirectLightBufferFilled_v20_20(void) { return mIndirectLightResultBuffer_v20_20.size(); }

#endif