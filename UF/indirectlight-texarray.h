#ifndef INDIRECT_TEXARRAY_H
#define INDIRECT_TEXARRAY_H

// Itersection Test

GLuint pIntersectMipmap_texarray;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint positionBufferUniform_pIntersectMipmap_texarray;
GLuint normalBufferUniform_pIntersectMipmap_texarray;
GLuint envMapUniform_pIntersectMipmap_texarray;
GLuint voxelTextureUniform_pIntersectMipmap_texarray;
GLuint bitmaskXORRaysUniform_pIntersectMipmap_texarray;
GLuint maxMipMapLevelUniform_pIntersectMipmap_texarray;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray;
GLuint voxelizingDirectionUniform_pIntersectMipmap_texarray;
GLuint voxelDiagonal_texarrayUniform_pIntersectMipmap_texarray;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap_texarray;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap_texarray;
GLuint samplingSequenceUniform_pIntersectMipmap_texarray;
GLuint currentRayUniform_pIntersectMipmap_texarray;
GLuint radiusUniform_pIntersectMipmap_texarray;
GLuint stepsUniform_pIntersectMipmap_texarray;
GLuint spreadUniform_pIntersectMipmap_texarray;
GLuint useRandRayUniform_pIntersectMipmap_texarray;
GLuint occlusionStrengthUniform_pIntersectMipmap_texarray;
GLuint envMapBrightnessUniform_pIntersectMipmap_texarray;
GLuint lightRotationAngleUniform_pIntersectMipmap_texarray;
GLuint invRaysUniform_pIntersectMipmap_texarray;
GLuint randTexSizeUniform_pIntersectMipmap_texarray;
GLuint randTexUniform_pIntersectMipmap_texarray;

GLuint dEpsUniform_pIntersectMipmap_texarray;
GLuint worldPosCameraUniform_pIntersectMipmap_texarray;


// Reflective Shadow Maps
GLuint pSpotLookup_texarray;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookup_texarray;
GLuint hitRayOriginBufferUniform_pSpotLookup_texarray;
GLuint positionSpotMapUniform_pSpotLookup_texarray;
GLuint colorSpotMapUniform_pSpotLookup_texarray;
GLuint normalSpotMapUniform_pSpotLookup_texarray;
GLuint voxelDiagonal_texarrayUniform_pSpotLookup_texarray;
GLuint distanceThresholdScaleUniform_pSpotLookup_texarray;
GLuint samplerContribUniform_pSpotLookup_texarray;
GLuint normalCheckUniform_pSpotLookup_texarray;
GLuint currentRayUniform_pSpotLookup_texarray;

GLuint mapLookupMatrixUniform_pSpotLookup_texarray;
GLuint spotDirectionUniform_pSpotLookup_texarray;
GLuint pixelSide_zNearUniform_pSpotLookup_texarray;

std::vector<GLuint> mIndirectLightResultBuffer_texarray;
std::vector<GLuint> mIntermediateBuffer_texarray;
std::vector<GLuint> mHitBuffer_texarray; 

BufferSize mCurrentBufferSize_texarray; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth_texarray;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight_texarray; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight_texarray;

GLuint fboHitAndDirOcclusion_texarray;

GLuint mTexRand2D_texarray; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D_texarray; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero_texarray;
GLuint samplerTexUniform_pClampToZero_texarray;
GLuint currentRayUniform_pClampToZero_texarray;

float sampleContrib_texarray;
float voxelDiagonal_texarray;


GLfloat   mIndirectLightScaleFactor_texarray;  	//scales brightness
GLint     mNumRays_texarray;
GLfloat   mDistanceThresholdScale_texarray;  	// Offsets for voxel intersection
bool      normalCheckForLightLookup_texarray;
GLint     mRandomPatternSize_texarray;   		// random texture
GLint 	  mMaxMipmapLevel_texarray;
GLfloat   mVoxelOffsetCosThetaScale_texarray; 	// Offsets for voxel intersection
GLfloat   mVoxelOffsetNormalScale_texarray; 		// Offsets for voxel intersection
GLfloat   mSamplingSequence_texarray[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   mRadius_texarray;
GLint     mNumSteps_texarray;
GLfloat   mSpread_texarray;
bool      mUseRandomRays_texarray;
GLfloat   mOcclusionStrength_texarray;
GLfloat   mEnvMapBrightness_texarray;


GLint createIndirectLightShaderProgram_texarray(void)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;


    // INTERSECTION TEST 

	vs = LoadShaders("./media/shaders/IntersectionTestMipmap-texarray.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/IntersectionTestMipmap-texarray.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pIntersectMipmap_texarray = glCreateProgram();

	glAttachShader(pIntersectMipmap_texarray, vs);
	glAttachShader(pIntersectMipmap_texarray, fs);
	
	glBindAttribLocation(pIntersectMipmap_texarray, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pIntersectMipmap_texarray, AMC_ATTRIBUTE_TEXCOORD0,  	"vTexcoord");

	glLinkProgram(pIntersectMipmap_texarray);

	glGetProgramiv(pIntersectMipmap_texarray, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap_texarray, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap_texarray, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Texarray : Intersection Test Mipmap Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap_texarray, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pIntersectMipmap_texarray, fs);
	glDeleteShader(fs);
	fs = 0;
    
    positionBufferUniform_pIntersectMipmap_texarray                  	= glGetUniformLocation(pIntersectMipmap_texarray, "positionBuffer");
    normalBufferUniform_pIntersectMipmap_texarray                    	= glGetUniformLocation(pIntersectMipmap_texarray, "normalBuffer");
	envMapUniform_pIntersectMipmap_texarray                          	= glGetUniformLocation(pIntersectMipmap_texarray, "envMap");
	voxelTextureUniform_pIntersectMipmap_texarray                    	= glGetUniformLocation(pIntersectMipmap_texarray, "voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap_texarray                  	= glGetUniformLocation(pIntersectMipmap_texarray, "bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap_texarray                  	= glGetUniformLocation(pIntersectMipmap_texarray, "maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray    	= glGetUniformLocation(pIntersectMipmap_texarray, "viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray = glGetUniformLocation(pIntersectMipmap_texarray, "inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap_texarray             	= glGetUniformLocation(pIntersectMipmap_texarray, "voxelizingDirection");
	voxelDiagonal_texarrayUniform_pIntersectMipmap_texarray             = glGetUniformLocation(pIntersectMipmap_texarray, "voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap_texarray        	= glGetUniformLocation(pIntersectMipmap_texarray, "voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap_texarray          	= glGetUniformLocation(pIntersectMipmap_texarray, "voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap_texarray                	= glGetUniformLocation(pIntersectMipmap_texarray, "samplingSequence");
    currentRayUniform_pIntersectMipmap_texarray                      	= glGetUniformLocation(pIntersectMipmap_texarray, "currentRay");
	radiusUniform_pIntersectMipmap_texarray                          	= glGetUniformLocation(pIntersectMipmap_texarray, "radius");
	stepsUniform_pIntersectMipmap_texarray                           	= glGetUniformLocation(pIntersectMipmap_texarray, "steps");
	spreadUniform_pIntersectMipmap_texarray                          	= glGetUniformLocation(pIntersectMipmap_texarray, "spread");
	useRandRayUniform_pIntersectMipmap_texarray                      	= glGetUniformLocation(pIntersectMipmap_texarray, "useRandRay");
	occlusionStrengthUniform_pIntersectMipmap_texarray               	= glGetUniformLocation(pIntersectMipmap_texarray, "occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap_texarray                	= glGetUniformLocation(pIntersectMipmap_texarray, "envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap_texarray             	= glGetUniformLocation(pIntersectMipmap_texarray, "lightRotationAngle");
	invRaysUniform_pIntersectMipmap_texarray                         	= glGetUniformLocation(pIntersectMipmap_texarray, "invRays");
	randTexSizeUniform_pIntersectMipmap_texarray						= glGetUniformLocation(pIntersectMipmap_texarray, "randTexSize");
	randTexUniform_pIntersectMipmap_texarray							= glGetUniformLocation(pIntersectMipmap_texarray, "randTex");

	// HIT POT SPOT LOOKUP

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/HitPointSpotLookup-texarray.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/HitPointSpotLookup-texarray.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookup_texarray = glCreateProgram();

	glAttachShader(pSpotLookup_texarray, vs);
	glAttachShader(pSpotLookup_texarray, fs);

	glBindAttribLocation(pSpotLookup_texarray, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookup_texarray, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookup_texarray);
	glGetProgramiv(pSpotLookup_texarray, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookup_texarray, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookup_texarray, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Texarray : Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookup_texarray, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookup_texarray, fs);
	glDeleteShader(fs);
	fs = 0;

    hitBufferUniform_pSpotLookup_texarray                = glGetUniformLocation(pSpotLookup_texarray, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookup_texarray       = glGetUniformLocation(pSpotLookup_texarray, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookup_texarray          = glGetUniformLocation(pSpotLookup_texarray, "positionSpotMap");
    normalSpotMapUniform_pSpotLookup_texarray            = glGetUniformLocation(pSpotLookup_texarray, "normalSpotMap");
	colorSpotMapUniform_pSpotLookup_texarray             = glGetUniformLocation(pSpotLookup_texarray, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookup_texarray          = glGetUniformLocation(pSpotLookup_texarray, "mapLookupMatrix");
	samplerContribUniform_pSpotLookup_texarray           = glGetUniformLocation(pSpotLookup_texarray, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookup_texarray   = glGetUniformLocation(pSpotLookup_texarray, "distanceThresholdScale");
	voxelDiagonal_texarrayUniform_pSpotLookup_texarray   = glGetUniformLocation(pSpotLookup_texarray, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookup_texarray          = glGetUniformLocation(pSpotLookup_texarray, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookup_texarray            = glGetUniformLocation(pSpotLookup_texarray, "spotDirection");
    normalCheckUniform_pSpotLookup_texarray              = glGetUniformLocation(pSpotLookup_texarray, "normalCheck");
    
	currentRayUniform_pSpotLookup_texarray			   	 = glGetUniformLocation(pSpotLookup_texarray, "currentRay");

	
	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero-texarray.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero-texarray.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero_texarray = glCreateProgram();

	glAttachShader(pClampToZero_texarray, vs);
	glAttachShader(pClampToZero_texarray, fs);

	glBindAttribLocation(pClampToZero_texarray, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero_texarray, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero_texarray);
	glGetProgramiv(pClampToZero_texarray, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero_texarray, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero_texarray, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Indirect Light - Texarray : Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero_texarray, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero_texarray, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero_texarray	= glGetUniformLocation(pClampToZero_texarray, "tex");
	currentRayUniform_pClampToZero_texarray	= glGetUniformLocation(pClampToZero_texarray, "currentRay");

	mCurrentBufferSize_texarray = FULL;

    return 0;
}

void createIndirectLightFBO_texarray(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer_texarray.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer_texarray.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_texarray.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer_texarray.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_texarray.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer_texarray.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_texarray.at(QUARTER));
	}
	
	if (mHitBuffer_texarray.size() > 0)
	{
		if (glIsTexture(mHitBuffer_texarray.at(FULL)))
		glDeleteTextures(1, &mHitBuffer_texarray.at(FULL));

		if (glIsTexture(mHitBuffer_texarray.at(HALF)))
		glDeleteTextures(1, &mHitBuffer_texarray.at(HALF));

		if (glIsTexture(mHitBuffer_texarray.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer_texarray.at(QUARTER));
	}

	if (mIntermediateBuffer_texarray.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer_texarray.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer_texarray.at(FULL));
		
		if (glIsTexture(mIntermediateBuffer_texarray.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer_texarray.at(HALF));

		if (glIsTexture(mIntermediateBuffer_texarray.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer_texarray.at(QUARTER));
	}

	if (fboIndirectLight_texarray)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_texarray);

		glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0); // indirect light
	}

	if (fboHitAndDirOcclusion_texarray)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_texarray);

		glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, 0, 0); // temporary texture
	}


	// create empty textures

	// indirect light
	mIndirectLightResultBuffer_texarray.push_back(createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));      // FULL res 
	mIndirectLightResultBuffer_texarray.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));  // HALF
	mIndirectLightResultBuffer_texarray.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));  // QUARTER

	// buffer for bounce ray hit positions
	mHitBuffer_texarray.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));
	mHitBuffer_texarray.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));
	mHitBuffer_texarray.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));

	// intermediate buffer
	mIntermediateBuffer_texarray.push_back(createEmpty2DArrayTexture(width,   height,   mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));
	mIntermediateBuffer_texarray.push_back(createEmpty2DArrayTexture(width/2, height/2, mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));
	mIntermediateBuffer_texarray.push_back(createEmpty2DArrayTexture(width/4, height/4, mNumRays_texarray, GL_RGBA16F, mNumRays_texarray));


	mBufferWidth_texarray.clear();
	mBufferWidth_texarray.push_back(width);
	mBufferWidth_texarray.push_back(width/2);
	mBufferWidth_texarray.push_back(width/4);
	mBufferHeight_texarray.clear();
	mBufferHeight_texarray.push_back(height);
	mBufferHeight_texarray.push_back(height/2);
	mBufferHeight_texarray.push_back(height/4);

	

	// fbo indirect light
	
	glGenFramebuffers(1, &fboIndirectLight_texarray);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_texarray);

	glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, mIndirectLightResultBuffer_texarray.at(mCurrentBufferSize_texarray), 0); // indirect light

	// debug
	// error checking
	fprintf(gpFile, "[FBO Status] Indirect Light : %s\n", checkFramebufferStatus().c_str());	

	glBindFramebuffer(GL_FRAMEBUFFER, 0);




	// fbo hit and direct occlusion

	glGenFramebuffers(1, &fboHitAndDirOcclusion_texarray);
	glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_texarray);
	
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

void createRandom2DTexture_texarray(void)
{
   if(glIsTexture(mTexRand2D_texarray))
      glDeleteTextures(1, &mTexRand2D_texarray);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize_texarray;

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
	mTexRand2D_texarray = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

void createSamplingSequence_texarray(void)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence_texarray[j][i] = 0; 
		}

	if(mHammersleySequence2D_texarray) delete[] mHammersleySequence2D_texarray; 
	mHammersleySequence2D_texarray = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D_texarray, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence_texarray[j][i]   = mHammersleySequence2D_texarray[i/2].x;
			mSamplingSequence_texarray[j][i+1] = mHammersleySequence2D_texarray[i/2].y;
		}
	}
}


GLint PrepareIndirectLightPipeline_texarray(void)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor_texarray   	= 10.0;
	mNumRays_texarray                    	= 5;
	mDistanceThresholdScale_texarray     	= 1.0;
	normalCheckForLightLookup_texarray   	= true;
	mRandomPatternSize_texarray          	= 16;
	mMaxMipmapLevel_texarray				= computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale_texarray   	= 0.6f;
	mVoxelOffsetNormalScale_texarray     	= 0.8f;
	mRadius_texarray                     	= 2.0;
	mNumSteps_texarray                   	= 52;
	mSpread_texarray                     	= 1.0;
	mUseRandomRays_texarray              	= true;
	mOcclusionStrength_texarray          	= 1.0;
	mEnvMapBrightness_texarray            = 5.0;

	sampleContrib_texarray				= 0.0;
	voxelDiagonal_texarray				= 0.0;

	//create2DBitmaskXORRays();

	createRandom2DTexture_texarray();

	createSamplingSequence_texarray();

    // shader program
    if (createIndirectLightShaderProgram_texarray() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Shader Program Failed. Exitting Now...\n");
		return -1;     
    }

    // buffers

    // fbo
    createIndirectLightFBO_texarray(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly_texarray(int currentray)
{
	glUseProgram(pSpotLookup_texarray);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glBindImageTexture(0, mHitBuffer_texarray.at(mCurrentBufferSize_texarray), 0, GL_FALSE, currentray, GL_READ_ONLY, GL_RGBA16F);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize_texarray));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookup_texarray, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookup_texarray, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookup_texarray, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookup_texarray, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookup_texarray, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookup_texarray, sampleContrib_texarray);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookup_texarray, mDistanceThresholdScale_texarray); 

		glUniform3fv(spotDirectionUniform_pSpotLookup_texarray, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonal_texarrayUniform_pSpotLookup_texarray, voxelDiagonal_texarray); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookup_texarray, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookup_texarray, normalCheckForLightLookup_texarray);

		glUniform1i(currentRayUniform_pSpotLookup_texarray, currentray);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);
}

void prepareIndirectLight_texarray(void)
{
	// code

   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal_texarray = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal_texarray << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib_texarray = mIndirectLightScaleFactor_texarray / mNumRays_texarray;


	glClearColor(0, 0, 0, 0);


	// render to Hit And Direct Occlusion

	glBindFramebuffer(GL_FRAMEBUFFER, fboHitAndDirOcclusion_texarray);

	glViewport(0, 0, mBufferWidth_texarray.at(mCurrentBufferSize_texarray), mBufferHeight_texarray.at(mCurrentBufferSize_texarray));


   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glDisable(GL_DEPTH_TEST);


	//  (intersection shader sets P.z = 100 if no hit )

	glUseProgram(pIntersectMipmap_texarray);

	// output will be in the following


	// Note - 4th parameter set to GL_TRUE - so 5th parameter will be ignored.

	glBindImageTexture(6, mHitBuffer_texarray.at(mCurrentBufferSize_texarray), 			0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);
		
	glBindImageTexture(7, mIntermediateBuffer_texarray.at(mCurrentBufferSize_texarray), 	0, GL_TRUE, 0, GL_WRITE_ONLY, GL_RGBA16F);


	TimerQueryBeginQuery(INTERSECT_QUERY_TEXARRAY);
	
	for (unsigned int i=0; i<mNumRays_texarray; i++)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(POSITION));
		glUniform1i(positionBufferUniform_pIntersectMipmap_texarray, 0);		

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(NORMAL));
		glUniform1i(normalBufferUniform_pIntersectMipmap_texarray, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap_texarray, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D_texarray);
		glUniform1i(randTexUniform_pIntersectMipmap_texarray, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap_texarray, 4);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap_texarray, 5);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap_texarray, mMaxMipmapLevel_texarray);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_texarray, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap_texarray, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonal_texarrayUniform_pIntersectMipmap_texarray, voxelDiagonal_texarray);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap_texarray, mVoxelOffsetCosThetaScale_texarray);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap_texarray, mVoxelOffsetNormalScale_texarray);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap_texarray, mNumRays_texarray, mSamplingSequence_texarray[mNumRays_texarray-1]);

		glUniform1i(currentRayUniform_pIntersectMipmap_texarray, i); // current ray - for now testing for single ray only

		glUniform1f(radiusUniform_pIntersectMipmap_texarray, mRadius_texarray);

		glUniform1i(stepsUniform_pIntersectMipmap_texarray, mNumSteps_texarray);

		glUniform1f(spreadUniform_pIntersectMipmap_texarray, mSpread_texarray);

		glUniform1f(useRandRayUniform_pIntersectMipmap_texarray, mUseRandomRays_texarray);

		glUniform1i(randTexSizeUniform_pIntersectMipmap_texarray, mRandomPatternSize_texarray);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap_texarray, 	mOcclusionStrength_texarray);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap_texarray, 	mEnvMapBrightness_texarray);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap_texarray, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap_texarray, 1.0 / mNumRays_texarray);

		
		// render geometry

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);

	}
	
	TimerQueryEndQuery(INTERSECT_QUERY_TEXARRAY);


	// hit positions for current ray are now in mHitBuffer_texarray
	// and directional occlusion value is accumulated in intermediate buffer
	
	
	// render to indirect light

	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_texarray);

	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light
	glClear(GL_COLOR_BUFFER_BIT);

	glBlendFunc(GL_ONE, GL_ONE); // ADD
	glEnable(GL_BLEND);

	TimerQueryBeginQuery(SPOT_LOOK_UP_QUERY_TEXARRAY);

	for(unsigned int i=0; i<mNumRays_texarray; i++)
	{
		// bounce light:
		if(mIndirectLightScaleFactor_texarray > 0.0001f)
		{
			// write to indirect light, read from hit buffer
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			spotLookupDrawOnly_texarray(i);
		}
	}
	
	TimerQueryEndQuery(SPOT_LOOK_UP_QUERY_TEXARRAY);

	// hit positions for current ray are now in mHitBuffer_texarray
	// and directional occlusion value is accumulated in intermediate buffer 0

	TimerQueryBeginQuery(CLAMP_TO_ZERO_QUERY_TEXARRAY);

	for (unsigned int i=0; i<mNumRays_texarray; i++)
	{
		glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

		// add directional occlusion component to indirect light buffer (is bound)
		// while clamping the RGB value to a minimal value of zero

		glUseProgram(pClampToZero_texarray); // uses program

		// read from mIntermediateBuffer_texarray 
		// (holds directional occlusion which has potential negative values 
		//  if high occlusion strength is set)
		glBindImageTexture(0, mIntermediateBuffer_texarray.at(mCurrentBufferSize_texarray), 0, GL_FALSE, i, GL_READ_ONLY, GL_RGBA16F);	

		glUniform1i(currentRayUniform_pClampToZero_texarray, i);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
		
	}  

	TimerQueryEndQuery(CLAMP_TO_ZERO_QUERY_TEXARRAY);
	
   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

void resizeIndirectLight_texarray(GLint width, GLint height)
{
	createIndirectLightFBO_texarray(width, height);

	prepareIndirectLight_texarray();
}

void setBufferSize_texarray(BufferSize size, GLint width, GLint height)
{
	// code

	mCurrentBufferSize_texarray = size;

	createIndirectLightFBO_texarray(width, height);

	prepareIndirectLight_texarray();
}

void deleteIndirectLight_texarray(void)
{
	if (fboIndirectLight_texarray)
	{
		glDeleteFramebuffers(1, &fboIndirectLight_texarray);
		fboIndirectLight_texarray = 0;
	}
	
	if (fboHitAndDirOcclusion_texarray)
	{
		glDeleteFramebuffers(1, &fboHitAndDirOcclusion_texarray);
		fboHitAndDirOcclusion_texarray = 0;
	}

	if (mTexRand2D_texarray)
	{
		glDeleteTextures(1, &mTexRand2D_texarray);
		mTexRand2D_texarray = 0;
	}

	if (pIntersectMipmap_texarray)
	{
		glDeleteProgram(pIntersectMipmap_texarray);
		pIntersectMipmap_texarray = 0;
	} 

	if (pSpotLookup_texarray)
	{
		glDeleteProgram(pSpotLookup_texarray);
		pSpotLookup_texarray = 0;
	}

	if (pClampToZero_texarray)
	{
		glDeleteProgram(pClampToZero_texarray);
		pClampToZero_texarray = 0;
	}
}	


GLuint getIndirectLightResult_texarray(void) { return mIndirectLightResultBuffer_texarray.at(mCurrentBufferSize_texarray); }
GLint  getCurrentBufferWidth_texarray(void)  { return mBufferWidth_texarray.at(mCurrentBufferSize_texarray); }
GLint  getCurrentBufferHeight_texarray(void) { return mBufferHeight_texarray.at(mCurrentBufferSize_texarray); }

GLuint isIndirectLightBufferFilled_texarray(void) { return mIndirectLightResultBuffer_texarray.size(); }

#endif