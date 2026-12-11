#ifndef INDIRECT_v20_6_H
#define INDIRECT_v20_6_H

// Itersection Test

GLuint pIntersectMipmap_v20_6;    ///< hierarchical intersection test with mipmapped voxel texture

GLuint positionBufferUniform_pIntersectMipmap_v20_6;
GLuint normalBufferUniform_pIntersectMipmap_v20_6;
GLuint envMapUniform_pIntersectMipmap_v20_6;
GLuint voxelTextureUniform_pIntersectMipmap_v20_6;
GLuint bitmaskXORRaysUniform_pIntersectMipmap_v20_6;
GLuint maxMipMapLevelUniform_pIntersectMipmap_v20_6;
GLuint viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6;
GLuint inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6;
GLuint voxelizingDirectionUniform_pIntersectMipmap_v20_6;
GLuint voxelDiagonalUniform_pIntersectMipmap_v20_6;
GLuint voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_6;
GLuint voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_6;
GLuint samplingSequenceUniform_pIntersectMipmap_v20_6;
GLuint currentRayUniform_pIntersectMipmap_v20_6;
GLuint radiusUniform_pIntersectMipmap_v20_6;
GLuint stepsUniform_pIntersectMipmap_v20_6;
GLuint spreadUniform_pIntersectMipmap_v20_6;
GLuint useRandRayUniform_pIntersectMipmap_v20_6;
GLuint occlusionStrengthUniform_pIntersectMipmap_v20_6;
GLuint envMapBrightnessUniform_pIntersectMipmap_v20_6;
GLuint lightRotationAngleUniform_pIntersectMipmap_v20_6;
GLuint invRaysUniform_pIntersectMipmap_v20_6;
GLuint randTexSizeUniform_pIntersectMipmap_v20_6;
GLuint randTexUniform_pIntersectMipmap_v20_6;



// Reflective Shadow Maps
GLuint pSpotLookup_v20_6;         ///< processes hit buffer, computes luminance emitted from hit point to ray origin

GLuint hitBufferUniform_pSpotLookup_v20_6;
GLuint hitRayOriginBufferUniform_pSpotLookup_v20_6;
GLuint positionSpotMapUniform_pSpotLookup_v20_6;
GLuint colorSpotMapUniform_pSpotLookup_v20_6;
GLuint normalSpotMapUniform_pSpotLookup_v20_6;
GLuint voxelDiagonalUniform_pSpotLookup_v20_6;
GLuint distanceThresholdScaleUniform_pSpotLookup_v20_6;
GLuint samplerContribUniform_pSpotLookup_v20_6;
GLuint normalCheckUniform_pSpotLookup_v20_6;
GLuint currentRayUniform_pSpotLookup_v20_6;
GLuint mapLookupMatrixUniform_pSpotLookup_v20_6;
GLuint spotDirectionUniform_pSpotLookup_v20_6;
GLuint pixelSide_zNearUniform_pSpotLookup_v20_6;

std::vector<GLuint> mIndirectLightResultBuffer_v20_6;
std::vector<GLuint> mIntermediateBuffer_v20_6;
std::vector<GLuint> mHitBuffer_v20_6; 
std::vector<GLuint> mDirectOcclusion_v20_6;

BufferSize mCurrentBufferSize_v20_6; 		///< Full, half or quarter resolution
std::vector<GLint> mBufferWidth_v20_6;  	///< Current result buffer resolution in pixel
std::vector<GLint> mBufferHeight_v20_6; 	///< Current result buffer resolution in pixel

GLuint fboIndirectLight_v20_6;

GLuint mTexRand2D_v20_6; ///< small 2D texture holding random values in [0, 1]

glm::vec2* mHammersleySequence2D_v20_6; // low-discrepancy sequence for first bounce ray generation

GLuint pClampToZero_v20_6;
GLuint samplerTexUniform_pClampToZero_v20_6;

float sampleContrib_v20_6;
float voxelDiagonal_v20_6;

GLfloat   mIndirectLightScaleFactor_v20_6;  	//scales brightness
GLint     mNumRays_v20_6;
GLfloat   mDistanceThresholdScale_v20_6;  	// Offsets for voxel intersection
bool      normalCheckForLightLookup_v20_6;
GLint     mRandomPatternSize_v20_6;   		// random texture
GLint 	  mMaxMipmapLevel_v20_6;
GLfloat   mVoxelOffsetCosThetaScale_v20_6; 	// Offsets for voxel intersection
GLfloat   mVoxelOffsetNormalScale_v20_6; 		// Offsets for voxel intersection
GLfloat   mSamplingSequence_v20_6[MAX_RAYS][2*MAX_RAYS]; // contains the hammersley values for the current number of rays, passed to the shader
GLfloat   mRadius_v20_6;
GLint     mNumSteps_v20_6;
GLfloat   mSpread_v20_6;
bool      mUseRandomRays_v20_6;
GLfloat   mOcclusionStrength_v20_6;
GLfloat   mEnvMapBrightness_v20_6;


GLint createIndirectLightShaderProgram_v20_6(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;
    
	GLuint vs = 0;
	GLuint fs = 0;
	//GLuint cs = 0;

    // INTERSECTION TEST 

	vs = LoadShaders("./media/shaders/IntersectionTestMipmap-v20_6.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/IntersectionTestMipmap-v20_6.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pIntersectMipmap_v20_6 = glCreateProgram();

	glAttachShader(pIntersectMipmap_v20_6, vs);
	glAttachShader(pIntersectMipmap_v20_6, fs);
	
	glBindAttribLocation(pIntersectMipmap_v20_6, AMC_ATTRIBUTE_POSITION, 	 "vPosition");
	glBindAttribLocation(pIntersectMipmap_v20_6, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");

	glLinkProgram(pIntersectMipmap_v20_6);

	glGetProgramiv(pIntersectMipmap_v20_6, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pIntersectMipmap_v20_6, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pIntersectMipmap_v20_6, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Intersection Test Mipmap Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pIntersectMipmap_v20_6, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pIntersectMipmap_v20_6, fs);
	glDeleteShader(fs);
	fs = 0;
    
    positionBufferUniform_pIntersectMipmap_v20_6                  	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"positionBuffer");
    normalBufferUniform_pIntersectMipmap_v20_6                    	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"normalBuffer");
	envMapUniform_pIntersectMipmap_v20_6                          	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"envMap");
	voxelTextureUniform_pIntersectMipmap_v20_6                    	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"voxelTexture");
    bitmaskXORRaysUniform_pIntersectMipmap_v20_6                  	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"bitmaskXORRays");
	maxMipMapLevelUniform_pIntersectMipmap_v20_6                  	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"maxMipMapLevel");
	viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6    	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"viewProjToUnitMatrixVoxelCam");
	inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6 = glGetUniformLocation(pIntersectMipmap_v20_6, 	"inverseViewProjToUnitMatrixVoxelCam");
	voxelizingDirectionUniform_pIntersectMipmap_v20_6             	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"voxelizingDirection");
	voxelDiagonalUniform_pIntersectMipmap_v20_6                   	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"voxelDiagonal");
    voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_6        	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"voxelOffsetCosThetaScale");
    voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_6          	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"voxelOffsetNormalScale");
	samplingSequenceUniform_pIntersectMipmap_v20_6                	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"samplingSequence");
    currentRayUniform_pIntersectMipmap_v20_6                      	= glGetUniformLocation(pIntersectMipmap_v20_6,		"currentRay");
	radiusUniform_pIntersectMipmap_v20_6                          	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"radius");
	stepsUniform_pIntersectMipmap_v20_6                           	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"steps");
	spreadUniform_pIntersectMipmap_v20_6                          	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"spread");
	useRandRayUniform_pIntersectMipmap_v20_6                      	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"useRandRay");
	occlusionStrengthUniform_pIntersectMipmap_v20_6               	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"occlusionStrength");
	envMapBrightnessUniform_pIntersectMipmap_v20_6                	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"envMapBrightness");
	lightRotationAngleUniform_pIntersectMipmap_v20_6             	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"lightRotationAngle");
	invRaysUniform_pIntersectMipmap_v20_6                         	= glGetUniformLocation(pIntersectMipmap_v20_6, 		"invRays");
	randTexSizeUniform_pIntersectMipmap_v20_6						= glGetUniformLocation(pIntersectMipmap_v20_6, 		"randTexSize");
	randTexUniform_pIntersectMipmap_v20_6							= glGetUniformLocation(pIntersectMipmap_v20_6, 		"randTex");

	// HIT POT SPOT LOOKUP

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/HitPointSpotLookup-v20_6.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/HitPointSpotLookup-v20_6.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pSpotLookup_v20_6 = glCreateProgram();

	glAttachShader(pSpotLookup_v20_6, vs);
	glAttachShader(pSpotLookup_v20_6, fs);

	glBindAttribLocation(pSpotLookup_v20_6, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pSpotLookup_v20_6, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pSpotLookup_v20_6);
	glGetProgramiv(pSpotLookup_v20_6, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSpotLookup_v20_6, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSpotLookup_v20_6, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Hit Pot Spot Lookup Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pSpotLookup_v20_6, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSpotLookup_v20_6, fs);
	glDeleteShader(fs);
	fs = 0;

    hitBufferUniform_pSpotLookup_v20_6                = glGetUniformLocation(pSpotLookup_v20_6, "hitBuffer");
    hitRayOriginBufferUniform_pSpotLookup_v20_6       = glGetUniformLocation(pSpotLookup_v20_6, "hitRayOriginBuffer"); // positions form gbuffer
	positionSpotMapUniform_pSpotLookup_v20_6          = glGetUniformLocation(pSpotLookup_v20_6, "positionSpotMap");
    normalSpotMapUniform_pSpotLookup_v20_6            = glGetUniformLocation(pSpotLookup_v20_6, "normalSpotMap");
	colorSpotMapUniform_pSpotLookup_v20_6             = glGetUniformLocation(pSpotLookup_v20_6, "colorSpotMap");
	mapLookupMatrixUniform_pSpotLookup_v20_6          = glGetUniformLocation(pSpotLookup_v20_6, "mapLookupMatrix");
	samplerContribUniform_pSpotLookup_v20_6           = glGetUniformLocation(pSpotLookup_v20_6, "sampleContrib");
    distanceThresholdScaleUniform_pSpotLookup_v20_6   = glGetUniformLocation(pSpotLookup_v20_6, "distanceThresholdScale");
	voxelDiagonalUniform_pSpotLookup_v20_6            = glGetUniformLocation(pSpotLookup_v20_6, "voxelDiagonal");
	pixelSide_zNearUniform_pSpotLookup_v20_6          = glGetUniformLocation(pSpotLookup_v20_6, "pixelSide_zNear");
	spotDirectionUniform_pSpotLookup_v20_6            = glGetUniformLocation(pSpotLookup_v20_6, "spotDirection");
    normalCheckUniform_pSpotLookup_v20_6              = glGetUniformLocation(pSpotLookup_v20_6, "normalCheck");
    
	//currentRayUniform_pSpotLookup_v20_6				= glGetUniformLocation(pSpotLookup_v20_6, "currentRay");

	
	// CLMAP TO ZERO

    iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/ClampToZero-v20_6.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/ClampToZero-v20_6.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pClampToZero_v20_6 = glCreateProgram();

	glAttachShader(pClampToZero_v20_6, vs);
	glAttachShader(pClampToZero_v20_6, fs);

	glBindAttribLocation(pClampToZero_v20_6, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(pClampToZero_v20_6, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");
	
	glLinkProgram(pClampToZero_v20_6);
	glGetProgramiv(pClampToZero_v20_6, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pClampToZero_v20_6, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pClampToZero_v20_6, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Clamp To Zero Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pClampToZero_v20_6, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pClampToZero_v20_6, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerTexUniform_pClampToZero_v20_6	= glGetUniformLocation(pClampToZero_v20_6, "tex");

	mCurrentBufferSize_v20_6 = FULL;

    return 0;
}

GLvoid createIndirectLightFBO_v20_6(GLint width, GLint height)
{
	// debug
	//fprintf(gpFile, "Window Width\t%d Height\t%d\n", width, height);

	// delete existing textures
	if (mIndirectLightResultBuffer_v20_6.size() > 0)
	{
		if (glIsTexture(mIndirectLightResultBuffer_v20_6.at(FULL)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_6.at(FULL));

		if (glIsTexture(mIndirectLightResultBuffer_v20_6.at(HALF)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_6.at(HALF));

		if (glIsTexture(mIndirectLightResultBuffer_v20_6.at(QUARTER)))
		glDeleteTextures(1, &mIndirectLightResultBuffer_v20_6.at(QUARTER));
	}
	
	if (mHitBuffer_v20_6.size() > 0)
	{
		if (glIsTexture(mHitBuffer_v20_6.at(FULL)))
		glDeleteTextures(1, &mHitBuffer_v20_6.at(FULL));

		if (glIsTexture(mHitBuffer_v20_6.at(HALF)))
		glDeleteTextures(1, &mHitBuffer_v20_6.at(HALF));

		if (glIsTexture(mHitBuffer_v20_6.at(QUARTER)))
		glDeleteTextures(1, &mHitBuffer_v20_6.at(QUARTER));
	}

	/*if (mDirectOcclusion_v20_6.size() > 0)
	{
		if (glIsTexture(mDirectOcclusion_v20_6.at(FULL)))
		glDeleteTextures(1, &mDirectOcclusion_v20_6.at(FULL));

		if (glIsTexture(mDirectOcclusion_v20_6.at(HALF)))
		glDeleteTextures(1, &mDirectOcclusion_v20_6.at(HALF));

		if (glIsTexture(mDirectOcclusion_v20_6.at(QUARTER)))
		glDeleteTextures(1, &mDirectOcclusion_v20_6.at(QUARTER));
	}*/

	if (mIntermediateBuffer_v20_6.size() > 0)
	{
		if (glIsTexture(mIntermediateBuffer_v20_6.at(FULL)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_6.at(FULL));
		
		if (glIsTexture(mIntermediateBuffer_v20_6.at(HALF)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_6.at(HALF));

		if (glIsTexture(mIntermediateBuffer_v20_6.at(QUARTER)))
		glDeleteTextures(1, &mIntermediateBuffer_v20_6.at(QUARTER));
	}

	if (fboIndirectLight_v20_6)
	{
		// detach textures

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_6);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0); // indirect light
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0); // hit buffer
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, 0, 0); // intermediate buffer
	
	}

	// create empty textures

	// FULL res
	mIndirectLightResultBuffer_v20_6.push_back(createEmpty2DTexture(width, height, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// HALF 
	mIndirectLightResultBuffer_v20_6.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));
	// QUARTER
	mIndirectLightResultBuffer_v20_6.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_LINEAR, GL_LINEAR));


	// buffer for bounce ray hit positions
	mHitBuffer_v20_6.push_back(createEmpty2DTexture(width,   height,   GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));
	mHitBuffer_v20_6.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));
	mHitBuffer_v20_6.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST));


	// intermediate buffer
	mIntermediateBuffer_v20_6.push_back(createEmpty2DTexture(width,   height,   GL_RGB16F, GL_RGB, GL_FLOAT));
	mIntermediateBuffer_v20_6.push_back(createEmpty2DTexture(width/2, height/2, GL_RGB16F, GL_RGB, GL_FLOAT));
	mIntermediateBuffer_v20_6.push_back(createEmpty2DTexture(width/4, height/4, GL_RGB16F, GL_RGB, GL_FLOAT));


	mBufferWidth_v20_6.clear();
	mBufferWidth_v20_6.push_back(width);
	mBufferWidth_v20_6.push_back(width/2);
	mBufferWidth_v20_6.push_back(width/4);
	mBufferHeight_v20_6.clear();
	mBufferHeight_v20_6.push_back(height);
	mBufferHeight_v20_6.push_back(height/2);
	mBufferHeight_v20_6.push_back(height/4);

	// fbo
	glGenFramebuffers(1, &fboIndirectLight_v20_6);
	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_6);

	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0); // indirect light
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mHitBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0);				 // hit buffer
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, mIntermediateBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0);		 // intermediate buffer
	
	glDrawBuffer(GL_COLOR_ATTACHMENT0);

	// debug
	// error checking
	//fprintf(gpFile, "[FBO Status] Indirect Light: %s\n", checkFramebufferStatus().c_str());
	
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid createRandom2DTexture_v20_6(GLvoid)
{
   if(glIsTexture(mTexRand2D_v20_6))
      glDeleteTextures(1, &mTexRand2D_v20_6);

	// 2D Random Texture for random rotation of rays

	GLint size = mRandomPatternSize_v20_6;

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
	mTexRand2D_v20_6 = createEmpty2DTexture(size, size, GL_RGBA16F, GL_RGB, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

GLvoid createSamplingSequence_v20_6(GLvoid)
{
	for(int j = 0; j < MAX_RAYS; j++)
		for(int i = 0; i < 2*MAX_RAYS; i++)
		{
			mSamplingSequence_v20_6[j][i] = 0; 
		}

	if(mHammersleySequence2D_v20_6) delete[] mHammersleySequence2D_v20_6; 
	mHammersleySequence2D_v20_6 = new glm::vec2[MAX_RAYS];

	int startSample = 0;
	for(int j = 0; j < MAX_RAYS; j++)
	{
		generateHammersleySequence(mHammersleySequence2D_v20_6, j+1);

		startSample += MAX_RAYS;

		for(int i = 0; i < 2 * MAX_RAYS; i+=2)
		{
			mSamplingSequence_v20_6[j][i]   = mHammersleySequence2D_v20_6[i/2].x;
			mSamplingSequence_v20_6[j][i+1] = mHammersleySequence2D_v20_6[i/2].y;
		}
	}
}

GLint PrepareIndirectLightPipeline_v20_6(GLvoid)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

	mIndirectLightScaleFactor_v20_6   = 10.0;
	mNumRays_v20_6                    = 5;
	mDistanceThresholdScale_v20_6     = 1.0;
	normalCheckForLightLookup_v20_6   = true;
	mRandomPatternSize_v20_6          = 16;
	mMaxMipmapLevel_v20_6			  = computeMaxLevel(mVoxelTextureResolution);
	mVoxelOffsetCosThetaScale_v20_6   = 0.6f;
	mVoxelOffsetNormalScale_v20_6     = 0.8f;
	mRadius_v20_6                     = 2.0;
	mNumSteps_v20_6                   = 52;
	mSpread_v20_6                     = 1.0;
	mUseRandomRays_v20_6              = true;
	mOcclusionStrength_v20_6          = 1.0;
	mEnvMapBrightness_v20_6           = 5.0;

	sampleContrib_v20_6				= 0.0;
	voxelDiagonal_v20_6				= 0.0;

	//create2DBitmaskXORRays(); /// created in indirectlight.h

	createRandom2DTexture_v20_6();

	createSamplingSequence_v20_6();

    // shader program
    if (createIndirectLightShaderProgram_v20_6() < 0)
    {
   		fprintf(gpFile, "Creating Indirect Light Shader Program Failed. Exitting Now...\n");
		return -1;     
    }

    // buffers

    // fbo
    createIndirectLightFBO_v20_6(mWindowWidth, mWindowHeight);

    return 0;
}


void spotLookupDrawOnly_v20_6(void)
{
	glUseProgram(pSpotLookup_v20_6);

	for(GLint spot = 0; spot < getNumSceneLights(); spot++)
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mHitBuffer_v20_6.at(mCurrentBufferSize_v20_6));
		glUniform1i(hitBufferUniform_pSpotLookup_v20_6, 0);
		
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(FULL).at(mCurrentBufferSize_v20_6));
		glUniform1i(hitRayOriginBufferUniform_pSpotLookup_v20_6, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_POSITION, spot));
		glUniform1i(positionSpotMapUniform_pSpotLookup_v20_6, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_NORMAL, spot));
		glUniform1i(normalSpotMapUniform_pSpotLookup_v20_6, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, getSpotMap(MAP_DIRECTLIGHT, spot));
		glUniform1i(colorSpotMapUniform_pSpotLookup_v20_6, 4);

		glUniformMatrix4fv(mapLookupMatrixUniform_pSpotLookup_v20_6, 1, GL_FALSE, &getSceneLightMapLookupMatrix(spot)[0][0]);
		
		glUniform1f(samplerContribUniform_pSpotLookup_v20_6, sampleContrib_v20_6);

		glUniform1f(distanceThresholdScaleUniform_pSpotLookup_v20_6, mDistanceThresholdScale_v20_6); 

		glUniform3fv(spotDirectionUniform_pSpotLookup_v20_6, 1, & ((getSceneLightSceneDirection(spot) * -1.0f)[0])); 

		glUniform1f(voxelDiagonalUniform_pSpotLookup_v20_6, voxelDiagonal_v20_6); 

		glUniform1f(pixelSide_zNearUniform_pSpotLookup_v20_6, getSceneLightPixelSide_zNear(spot)); 

		glUniform1i(normalCheckUniform_pSpotLookup_v20_6, normalCheckForLightLookup_v20_6);

		//glUniform1i(currentRayUniform_pSpotLookup_v20_6, currentRay);

		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	}

	glUseProgram(0);
}

GLvoid prepareIndirectLight_v20_6(GLvoid)
{
	// code

   	// compute size of a voxel in world coordinates

	Frustum f = getFrustum();
	float vX = f.width  / mVoxelTextureResX;
	float vY = f.height / mVoxelTextureResY;
	float vZ = f.zRange / 128;
	voxelDiagonal_v20_6 = sqrt(vX * vX + vY * vY + vZ * vZ);

	// debug
	//cout << "vX " << vX << endl;
	//cout << "vY " << vY << endl;
	//cout << "vZ " << vZ << endl;
	//cout << "voxel diagonal " << voxelDiagonal_v20_6 << endl;
   
   	// The contribution of one sample (a ray) 
   	// corresponds to a user defines scale factor and 
   	// the number of samples (rays) per pixel
   	sampleContrib_v20_6 = mIndirectLightScaleFactor_v20_6 / mNumRays_v20_6;



	glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_6);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mHitBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0);                                                                                                                                     


	glViewport(0, 0, mBufferWidth_v20_6.at(mCurrentBufferSize_v20_6), mBufferHeight_v20_6.at(mCurrentBufferSize_v20_6));

	glDrawBuffer(GL_COLOR_ATTACHMENT4); // intermediate buffer
	glClearColor(0, 0, 0, 0);
	glClear(GL_COLOR_BUFFER_BIT);
	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light
	glClear(GL_COLOR_BUFFER_BIT);

   	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBlendFunc(GL_ONE, GL_ONE); // ADD
	glEnable(GL_BLEND);

	glDisable(GL_DEPTH_TEST);

	for(int i = 0; i < mNumRays_v20_6; i++)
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

		glUseProgram(pIntersectMipmap_v20_6);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(POSITION));
		glUniform1i(positionBufferUniform_pIntersectMipmap_v20_6, 0);		

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, mGBuffer.at(0).at(NORMAL));
		glUniform1i(normalBufferUniform_pIntersectMipmap_v20_6, 1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, mEnvMapTexture);
		glUniform1i(envMapUniform_pIntersectMipmap_v20_6, 2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, mTexRand2D_v20_6);
		glUniform1i(randTexUniform_pIntersectMipmap_v20_6, 3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, mBinaryVoxelTexture);
		glUniform1i(voxelTextureUniform_pIntersectMipmap_v20_6, 4);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, texturePoolGet("bitmaskXORRays")); 
		glUniform1i(bitmaskXORRaysUniform_pIntersectMipmap_v20_6, 5);

		glUniform1i(maxMipMapLevelUniform_pIntersectMipmap_v20_6, mMaxMipmapLevel_v20_6);

		glUniformMatrix4fv(viewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6, 1, GL_FALSE, &getViewProjectionToUnitMatrix()[0][0]);

		glUniformMatrix4fv(inverseViewProjToUnitMatrixVoxelCamUniform_pIntersectMipmap_v20_6, 1, GL_FALSE, &getInverseViewProjectionToUnitMatrix()[0][0]);

		glUniform3fv(voxelizingDirectionUniform_pIntersectMipmap_v20_6, 1, &getViewDirection()[0]);

		glUniform1f(voxelDiagonalUniform_pIntersectMipmap_v20_6, voxelDiagonal_v20_6);

		glUniform1f(voxelOffsetCosThetaScaleUniform_pIntersectMipmap_v20_6, mVoxelOffsetCosThetaScale_v20_6);

		glUniform1f(voxelOffsetNormalScaleUniform_pIntersectMipmap_v20_6, mVoxelOffsetNormalScale_v20_6);

		glUniform2fv(samplingSequenceUniform_pIntersectMipmap_v20_6, mNumRays_v20_6, mSamplingSequence_v20_6[mNumRays_v20_6-1]);

		glUniform1i(currentRayUniform_pIntersectMipmap_v20_6, i);

		glUniform1f(radiusUniform_pIntersectMipmap_v20_6, mRadius_v20_6);

		glUniform1i(stepsUniform_pIntersectMipmap_v20_6, mNumSteps_v20_6);

		glUniform1f(spreadUniform_pIntersectMipmap_v20_6, mSpread_v20_6);

		glUniform1f(useRandRayUniform_pIntersectMipmap_v20_6, mUseRandomRays_v20_6);

		glUniform1i(randTexSizeUniform_pIntersectMipmap_v20_6, mRandomPatternSize_v20_6);

		glUniform1f(occlusionStrengthUniform_pIntersectMipmap_v20_6, 	mOcclusionStrength_v20_6);
		
		glUniform1f(envMapBrightnessUniform_pIntersectMipmap_v20_6, 	mEnvMapBrightness_v20_6);

		glUniform1f(lightRotationAngleUniform_pIntersectMipmap_v20_6, envMapGetRotationAngle());

		glUniform1f(invRaysUniform_pIntersectMipmap_v20_6, 1.0 / mNumRays_v20_6);


		
		glBindVertexArray(vao_quad);
		glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
		glBindVertexArray(0);
	
		// hit positions for current ray are now in mHitBuffer_v20_6
		// and directional occlusion value is accumulated in intermediate buffer 0

		// bounce light:
		if(mIndirectLightScaleFactor_v20_6 > 0.0001f)
		{
			// write to indirect light, read from hit buffer
			glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

			spotLookupDrawOnly_v20_6();
		}
	}
      
	// hit positions for current ray are now in mHitBuffer_v20_6
	// and directional occlusion value is accumulated in intermediate buffer 0

   	glDrawBuffer(GL_COLOR_ATTACHMENT0); // indirect light

	// add directional occlusion component to indirect light buffer (is bound)
	// while clamping the RGB value to a minimal value of zero

   	glUseProgram(pClampToZero_v20_6); // uses program

	// read from mIntermediateBuffer_v20_6 
	// (holds directional occlusion which has potential negative values 
	//  if high occlusion strength is set)
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mIntermediateBuffer_v20_6.at(mCurrentBufferSize_v20_6));
	
   	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
      

   	glDisable(GL_BLEND);

   	glDepthMask(GL_TRUE);

	glViewport(0, 0, mWindowWidth, mWindowHeight);
}

GLvoid resizeIndirectLight_v20_6(GLint width, GLint height)
{
	createIndirectLightFBO_v20_6(width, height);

	prepareIndirectLight_v20_6();
}

/*
GLvoid setBufferSize(BufferSize size, GLint width, GLint height)
{
	/*if (size != mCurrentBufferSize_v20_6)
	{
		mCurrentBufferSize_v20_6 = size;

		glBindFramebuffer(GL_FRAMEBUFFER, fboIndirectLight_v20_6);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mIndirectLightResultBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, mIntermediateBuffer_v20_6.at(mCurrentBufferSize_v20_6), 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	prepareIndirectLight_v20_6();*/

	/*mCurrentBufferSize_v20_6 = size;

	createIndirectLightFBO_v20_6(width, height);

	prepareIndirectLight_v20_6();
}
*/

GLvoid deleteIndirectLight_v20_6(GLvoid)
{
	if (fboIndirectLight_v20_6)
	{
		glDeleteFramebuffers(1, &fboIndirectLight_v20_6);
		fboIndirectLight_v20_6 = 0;
	}
	
	if (mTexRand2D_v20_6)
	{
		glDeleteTextures(1, &mTexRand2D_v20_6);
		mTexRand2D_v20_6 = 0;
	}

	if (pIntersectMipmap_v20_6)
	{
		glDeleteProgram(pIntersectMipmap_v20_6);
		pIntersectMipmap_v20_6 = 0;
	} 

	if (pSpotLookup_v20_6)
	{
		glDeleteProgram(pSpotLookup_v20_6);
		pSpotLookup_v20_6 = 0;
	}

	if (pClampToZero_v20_6)
	{
		glDeleteProgram(pClampToZero_v20_6);
		pClampToZero_v20_6 = 0;
	}
}	

GLuint getIndirectLightResult_v20_6(GLvoid) { return mIndirectLightResultBuffer_v20_6.at(mCurrentBufferSize_v20_6); }
GLint  getCurrentBufferWidth_v20_6(GLvoid)  { return mBufferWidth_v20_6.at(mCurrentBufferSize_v20_6); }
GLint  getCurrentBufferHeight_v20_6(GLvoid) { return mBufferHeight_v20_6.at(mCurrentBufferSize_v20_6); }

GLuint isIndirectLightBufferFilled_v20_6(GLvoid) { return mIndirectLightResultBuffer_v20_6.size(); }

#endif