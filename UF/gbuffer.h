/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef GBUFFER_H
#define GBUFFER_H

GLuint pGBuffer;
GLuint projectionMatrixUniform_pGBuffer;
GLuint modelViewMatrixUniform_pGBuffer;
GLuint inverseViewMatrixUniform_pGBuffer;
GLuint diffuseTextureSampler_pGBuffer;
GLuint colorTextureSampler_pGbuffer;
GLuint normalMapTextureSampler_pGBuffer;

GLint mWindowWidth;  ///< OpenGL window width
GLint mWindowHeight; ///< OpenGL window height

std::vector<std::vector<GLuint>> mGBuffer; ///< contains G Buffer textures

GLuint mIntermediateGBuffer; ///< for direct illumintation accumulation

GLuint fboGBuffer;

GLuint fboLowRes;

GLuint mDepthBuffer; ///< for depth test

GLuint mRandShadowSamplesTex;

GLuint pPointLighting;
GLuint positionBufferUniform_pPointLighting;
GLuint normalBufferUniform_pPointLighting;
GLuint materialBufferUniform_pPointLighting;
GLuint envMapUniform_pPointLighting;
GLuint eyePosUniform_pPointLighting;
GLuint leftBottomNearUniform_pPointLighting;
GLuint upUniform_pPointLighting;
GLuint rightUniform_pPointLighting;
GLuint envMapRotationAngleUniform_pPointLighting;
GLuint lightPosUniform_pPointLighting;
GLuint IUniform_pPointLighting;
GLuint constantAttenuationUniform_pPointLighting;
GLuint linearAttenuationUniform_pPointLighting;
GLuint quadraticAttenuationUniform_pPointLighting;

GLuint pPointShadow;
GLuint shadowViewProjMatrices_pPointShadow[4];
GLuint positionBufferUniform_pPointShadow;
GLuint radiusUniform_pPointShadow;
GLuint invShadowMapSizeUniform_pPointShadow;
GLuint lightIndexUniform_pPointShadow;
GLuint shadowMapSamplerUniform_pPointShadow;
GLuint lightPosUniform_pPointShadow;

GLuint pSpotLighting;
GLuint positionBufferUniform_pSpotLighting;
GLuint normalBufferUniform_pSpotLighting;
GLuint materialBufferUniform_pSpotLighting;
GLuint envMapUniform_pSpotLighting;
GLuint eyePosUniform_pSpotLighting;
GLuint leftBottomNearUniform_pSpotLighting;
GLuint upUniform_pSpotLighting;
GLuint rightUniform_pSpotLighting;
GLuint envMapRotationAngleUniform_pSpotLighting;
GLuint lightPosUniform_pSpotLighting;
GLuint IUniform_pSpotLighting;
GLuint constantAttenuationUniform_pSpotLighting;
GLuint quadraticAttenuationUniform_pSpotLighting;
GLuint spotDirectionUniform_pSpotLighting;
GLuint spotCosCutoffUniform_pSpotLighting;
GLuint spotInnerCosCutoffUniform_pSpotLighting;
GLuint spotExponentUniform_pSpotLighting;

GLuint pSpotShadow;
GLuint projectionMatrixUniform_pSpotShadow;
GLuint modelViewMatrixUniform_pSpotShadow;
GLuint positionBufferUniform_pSpotShadow;
GLuint shadowMapUniform_pSpotShadow;
GLuint randTexUniform_pSpotShadow;
GLuint randTexSizeUniform_pSpotShadow;
GLuint pixelOffsetUniform_pSpotShadow;
GLuint lowQualityUniform_pSpotShadow;
GLuint shadowMapEpsUniform_pSpotShadow;
GLuint mapLookupMatrixUniform_pSpotShadow;

GLfloat mShadowEpsilon;

bool withSpotShadows;
bool withPointShadows;

GLint mCurrentILBufferSize; // FULL / HALF / QUARTER

GLint getCurrentILBufferSize() { return mCurrentILBufferSize; }

GLint createGbufferShaderProgram(GLvoid)
{
    // GBuffer
    GLint iProgramLinkStatus = 0;
    GLint iInfoLogLength     = 0;
    GLchar *szInfoLog        = NULL;

    GLuint vs = LoadShaders("./media/shaders/GBuffer.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    GLuint fs = LoadShaders("./media/shaders/GBuffer.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program
    pGBuffer = glCreateProgram();

    glAttachShader(pGBuffer, vs);
    glAttachShader(pGBuffer, fs);

    // prelinking binding to vertex attribute
    glBindAttribLocation(pGBuffer, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pGBuffer, AMC_ATTRIBUTE_NORMALS,   "vNormal");
    glBindAttribLocation(pGBuffer, AMC_ATTRIBUTE_TANGENTS,  "vTangent");
    glBindAttribLocation(pGBuffer, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");
    
    // link the shader
    glLinkProgram(pGBuffer);
    glGetProgramiv(pGBuffer, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pGBuffer, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pGBuffer, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "GBuffer Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }    
    }

    glDetachShader(pGBuffer, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pGBuffer, fs);
    glDeleteShader(fs);
    fs = 0;

    projectionMatrixUniform_pGBuffer    = glGetUniformLocation(pGBuffer, "projectionMatrix");
    modelViewMatrixUniform_pGBuffer     = glGetUniformLocation(pGBuffer, "modelViewMatrix");
    inverseViewMatrixUniform_pGBuffer   = glGetUniformLocation(pGBuffer, "inverseViewMatrix");
    
    diffuseTextureSampler_pGBuffer      = glGetUniformLocation(pGBuffer, "diffuseTexture");
    colorTextureSampler_pGbuffer        = glGetUniformLocation(pGBuffer, "colorTexture");
    normalMapTextureSampler_pGBuffer    = glGetUniformLocation(pGBuffer, "normalMapTexture");


    // Point Light

    iProgramLinkStatus = 0;
    iInfoLogLength     = 0;
    szInfoLog          = NULL;

    vs = LoadShaders("./media/shaders/PointLighting.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    fs = LoadShaders("./media/shaders/PointLighting.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    pPointLighting = glCreateProgram();

    glAttachShader(pPointLighting, vs);
    glAttachShader(pPointLighting, fs);

    glBindAttribLocation(pPointLighting, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pPointLighting, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

    glLinkProgram(pPointLighting);
    glGetProgramiv(pPointLighting, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pPointLighting, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pPointLighting, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "Spot Lighting Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }    
    }

    glDetachShader(pPointLighting, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pPointLighting, fs);
    glDeleteShader(fs);
    fs = 0;

    positionBufferUniform_pPointLighting         = glGetUniformLocation(pPointLighting, "positionBuffer");
    normalBufferUniform_pPointLighting           = glGetUniformLocation(pPointLighting, "normalBuffer");
    materialBufferUniform_pPointLighting         = glGetUniformLocation(pPointLighting, "materialBuffer");
    envMapUniform_pPointLighting                 = glGetUniformLocation(pPointLighting, "envMap");
    eyePosUniform_pPointLighting                 = glGetUniformLocation(pPointLighting, "eyePos");
    leftBottomNearUniform_pPointLighting         = glGetUniformLocation(pPointLighting, "leftBottomNear");
    upUniform_pPointLighting                     = glGetUniformLocation(pPointLighting, "up");
    rightUniform_pPointLighting                  = glGetUniformLocation(pPointLighting, "right");
    envMapRotationAngleUniform_pPointLighting    = glGetUniformLocation(pPointLighting, "envMapRotationAngle");
    lightPosUniform_pPointLighting               = glGetUniformLocation(pPointLighting, "lightPos");
    IUniform_pPointLighting                      = glGetUniformLocation(pPointLighting, "I");
    constantAttenuationUniform_pPointLighting    = glGetUniformLocation(pPointLighting, "constantAttenuation");
    linearAttenuationUniform_pPointLighting      = glGetUniformLocation(pPointLighting, "linearAttenuation");
    quadraticAttenuationUniform_pPointLighting   = glGetUniformLocation(pPointLighting, "quadraticAttenuation");


    // Spot Light

    iProgramLinkStatus = 0;
    iInfoLogLength     = 0;
    szInfoLog          = NULL;

    vs = LoadShaders("./media/shaders/SpotLighting.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    fs = LoadShaders("./media/shaders/SpotLighting.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    pSpotLighting = glCreateProgram();

    glAttachShader(pSpotLighting, vs);
    glAttachShader(pSpotLighting, fs);

    glBindAttribLocation(pSpotLighting, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pSpotLighting, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

    glLinkProgram(pSpotLighting);
    glGetProgramiv(pSpotLighting, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pSpotLighting, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pSpotLighting, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "Spot Lighting Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }    
    }

    glDetachShader(pSpotLighting, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pSpotLighting, fs);
    glDeleteShader(fs);
    fs = 0;

    positionBufferUniform_pSpotLighting         = glGetUniformLocation(pSpotLighting, "positionBuffer");
    normalBufferUniform_pSpotLighting           = glGetUniformLocation(pSpotLighting, "normalBuffer");
    materialBufferUniform_pSpotLighting         = glGetUniformLocation(pSpotLighting, "materialBuffer");
    envMapUniform_pSpotLighting                 = glGetUniformLocation(pSpotLighting, "envMap");
    eyePosUniform_pSpotLighting                 = glGetUniformLocation(pSpotLighting, "eyePos");
    leftBottomNearUniform_pSpotLighting         = glGetUniformLocation(pSpotLighting, "leftBottomNear");
    upUniform_pSpotLighting                     = glGetUniformLocation(pSpotLighting, "up");
    rightUniform_pSpotLighting                  = glGetUniformLocation(pSpotLighting, "right");
    envMapRotationAngleUniform_pSpotLighting    = glGetUniformLocation(pSpotLighting, "envMapRotationAngle");
    lightPosUniform_pSpotLighting               = glGetUniformLocation(pSpotLighting, "lightPos");
    IUniform_pSpotLighting                      = glGetUniformLocation(pSpotLighting, "I");
    constantAttenuationUniform_pSpotLighting    = glGetUniformLocation(pSpotLighting, "constantAttenuation");
    quadraticAttenuationUniform_pSpotLighting   = glGetUniformLocation(pSpotLighting, "quadraticAttenuation");
    spotDirectionUniform_pSpotLighting          = glGetUniformLocation(pSpotLighting, "spotDirection");
    spotCosCutoffUniform_pSpotLighting          = glGetUniformLocation(pSpotLighting, "spotCosCutoff");
    spotInnerCosCutoffUniform_pSpotLighting     = glGetUniformLocation(pSpotLighting, "spotInnerCosCutoff");
    spotExponentUniform_pSpotLighting           = glGetUniformLocation(pSpotLighting, "spotExponent");



    // Point Shadow
    
    iProgramLinkStatus = 0;
    iInfoLogLength     = 0;
    szInfoLog          = NULL;


    // vertex shader
    vs = LoadShaders("./media/shaders/PointShadow.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    // fragment shader
    fs = LoadShaders("./media/shaders/PointShadow.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program
    pPointShadow = glCreateProgram();

    glAttachShader(pPointShadow, vs);
    glAttachShader(pPointShadow, fs);

    // prelinking binding to vertex attribute
    glBindAttribLocation(pPointShadow, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pPointShadow, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

    // link the shader
    glLinkProgram(pPointShadow);
    glGetProgramiv(pPointShadow, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pPointShadow, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pPointShadow, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "Spot Shadow Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }    
    }

    glDetachShader(pPointShadow, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pPointShadow, fs);
    glDeleteShader(fs);
    fs = 0;

    // postlinking
    shadowViewProjMatrices_pPointShadow[0] = glGetUniformLocation(pPointShadow, "shadowViewProjMatrices[0]");
    shadowViewProjMatrices_pPointShadow[1] = glGetUniformLocation(pPointShadow, "shadowViewProjMatrices[1]");
    shadowViewProjMatrices_pPointShadow[2] = glGetUniformLocation(pPointShadow, "shadowViewProjMatrices[2]");
    shadowViewProjMatrices_pPointShadow[3] = glGetUniformLocation(pPointShadow, "shadowViewProjMatrices[3]");
    
    positionBufferUniform_pPointShadow        = glGetUniformLocation(pPointShadow, "positionBuffer");
    radiusUniform_pPointShadow                = glGetUniformLocation(pPointShadow, "radius");
    invShadowMapSizeUniform_pPointShadow      = glGetUniformLocation(pPointShadow, "invShadowMapSize");
    lightPosUniform_pPointShadow              = glGetUniformLocation(pPointShadow, "lightPos");
    shadowMapSamplerUniform_pPointShadow      = glGetUniformLocation(pPointShadow, "shadowMap");


    // Spot Shadow

    iProgramLinkStatus = 0;
    iInfoLogLength     = 0;
    szInfoLog          = NULL;


    // vertex shader
    vs = LoadShaders("./media/shaders/SpotShadow.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    // fragment shader
    fs = LoadShaders("./media/shaders/SpotShadow.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program
    pSpotShadow = glCreateProgram();

    glAttachShader(pSpotShadow, vs);
    glAttachShader(pSpotShadow, fs);

    // prelinking binding to vertex attribute
    glBindAttribLocation(pSpotShadow, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pSpotShadow, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

    // link the shader
    glLinkProgram(pSpotShadow);
    glGetProgramiv(pSpotShadow, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pSpotShadow, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pSpotShadow, iInfoLogLength, &written, szInfoLog);
                fprintf(gpFile, "Spot Shadow Shader Program Link Log : %s\n", szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }    
    }

    glDetachShader(pSpotShadow, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pSpotShadow, fs);
    glDeleteShader(fs);
    fs = 0;

    // postlinking
    projectionMatrixUniform_pSpotShadow   = glGetUniformLocation(pSpotShadow, "projectionMatrix");
    modelViewMatrixUniform_pSpotShadow    = glGetUniformLocation(pSpotShadow, "modelViewMatrix");  
    positionBufferUniform_pSpotShadow     = glGetUniformLocation(pSpotShadow, "positionBuffer");
    shadowMapUniform_pSpotShadow          = glGetUniformLocation(pSpotShadow, "shadowMap");
    randTexUniform_pSpotShadow            = glGetUniformLocation(pSpotShadow, "randTex");
    randTexSizeUniform_pSpotShadow        = glGetUniformLocation(pSpotShadow, "randTexSize");
    pixelOffsetUniform_pSpotShadow        = glGetUniformLocation(pSpotShadow, "pixelOffset");
    lowQualityUniform_pSpotShadow         = glGetUniformLocation(pSpotShadow, "lowQuality");
    shadowMapEpsUniform_pSpotShadow       = glGetUniformLocation(pSpotShadow, "shadowMapEps");
    mapLookupMatrixUniform_pSpotShadow    = glGetUniformLocation(pSpotShadow, "mapLookupMatrix");


    return 0;
}

GLvoid createGBufferFBO(GLint width, GLint height)
{   

    // delete already existing
    if (mGBuffer.size() > 0)
    {
        if (glIsTexture(mGBuffer.at(FULL).at(POSITION)))
            glDeleteTextures(1, &mGBuffer.at(FULL).at(POSITION));
        if (glIsTexture(mGBuffer.at(FULL).at(NORMAL)))
            glDeleteTextures(1, & mGBuffer.at(FULL).at(NORMAL));
        if (glIsTexture(mGBuffer.at(FULL).at(MATERIAL)))
            glDeleteTextures(1, &mGBuffer.at(FULL).at(MATERIAL));
        if (glIsTexture(mGBuffer.at(FULL).at(DIRECTLIGHT)))
            glDeleteTextures(1, &mGBuffer.at(FULL).at(DIRECTLIGHT));

        if  (glIsTexture(mIntermediateGBuffer))
            glDeleteTextures(1, &mIntermediateGBuffer);
    }

    if (fboLowRes)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, fboLowRes);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
    }

    if (fboGBuffer)
    {   
        // detach already existing shaders
        glBindFramebuffer(GL_FRAMEBUFFER, fboGBuffer);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, 0, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, 0, 0);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, 0, 0);
    }

    // create empty textures

    // GBuffer: position, normal, material ( full resoultion )
    std::vector<GLuint> pnmd;
    pnmd.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    pnmd.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    pnmd.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    pnmd.push_back(createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    mGBuffer.push_back(pnmd);
    // material buffer for spatial upsampling in half and quarter resolution
    std::vector<GLuint> pnm;
    pnm.push_back(0);
    pnm.push_back(0);
    pnm.push_back(createEmpty2DTexture(width/2, height/2, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    mGBuffer.push_back(pnm);
    pnm.clear();
    pnm.push_back(0);
    pnm.push_back(0);
    pnm.push_back(createEmpty2DTexture(width/4, height/4, GL_RGBA16F, GL_RGBA, GL_FLOAT));
    
    // Intermediate buffer for direct light computation
    mIntermediateGBuffer = createEmpty2DTexture(width, height, GL_RGBA16F, GL_RGBA, GL_FLOAT);

    glGenFramebuffers(1, &fboLowRes);

    // gbuffer fbo
    glGenFramebuffers(1, &fboGBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, fboGBuffer);

    // attach render buffer object "depth buffer" to FBO for depth test
    glGenRenderbuffers(1, &mDepthBuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, mDepthBuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, mDepthBuffer);

    // bind textures to color attachment points
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mGBuffer.at(FULL).at(POSITION), 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mGBuffer.at(FULL).at(NORMAL), 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, mGBuffer.at(FULL).at(MATERIAL), 0);     // rhoDiffuse / PI, specExponent                                                                      
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, mGBuffer.at(FULL).at(DIRECTLIGHT), 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT4, GL_TEXTURE_2D, mIntermediateGBuffer, 0);

    glDrawBuffers(5, buffers01234);
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    //fprintf(gpFile, "[FBO Status] GBuffer: %s\n", checkFramebufferStatus().c_str());

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid computeJitteredShadowSamples(GLvoid)
{
    GLint wTexRand = 64;
    GLint hTexRand = 64;

    vector<GLfloat> data;
    for (GLint y = 0; y < hTexRand; y++)
        for (GLint x = 0; x < wTexRand; x++)
        {
            GLfloat randAngle = 2.0f * F_PI * (rand() / RAND_MAX);
            data.push_back(cos(randAngle));
            data.push_back(sin(randAngle));

        }

    mRandShadowSamplesTex = createEmpty2DTexture(wTexRand, hTexRand, GL_RG16F, GL_RG, GL_FLOAT, GL_NEAREST, GL_NEAREST, &data[0]);
}

GLint PrepareGbufferPipeline(GLvoid)
{
    // code

    mWindowWidth  = WindowWidth;
    mWindowHeight = WindowHeight;

    withSpotShadows  = true;
    withPointShadows = true;

    mShadowEpsilon = 0.0001f; // Shadow mapping offset

    mCurrentILBufferSize = 0;

    computeJitteredShadowSamples();

    // shader program
    if (createGbufferShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Gbuffer Shader Program Failed. Exitting Now...\n");
        return -1;
    }

    // buffers

    // fbo
    createGBufferFBO(mWindowWidth, mWindowHeight);


    return 0;
}



GLvoid deferredShading(GLuint positionBuffer,
                       GLuint normalBuffer,
                       GLuint materialBuffer,
                       GLuint mIntermediateBuffer,
                       GLuint fbo,
                       GLenum directLightAttachment,
                       GLenum intermediateAttachment)
{

    // GBuffer has world spaced positions, normals, material

    // Now accumulate the illumination contribution from all lights
    // 1a: write illuminance into direct-light-texture
    // 1b: multiply this illuminance with current lights shadow
    // 1c: add current illumination to direct light buffer

    // Draw only to DirectLight-Buffer
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glDrawBuffer(directLightAttachment);

    //debug
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        fprintf(gpFile, "  <>   [FBO Status] While Deferred Shading: %s\n", checkFramebufferStatus().c_str());
        return;
    }

    glDepthMask(GL_FALSE);
    glDisable(GL_DEPTH_TEST);

    const camFrustum& f         = mCamera->getFrustum();
    glm::vec4 leftBottomNear    = mCamera->getInverseViewMatrix() * glm::vec4(f.left,  f.bottom, -f.zNear, 1.0);
    glm::vec4 leftTopNear       = mCamera->getInverseViewMatrix() * glm::vec4(f.left,  f.top,    -f.zNear, 1.0);
    glm::vec4 rightBottomNear   = mCamera->getInverseViewMatrix() * glm::vec4(f.right, f.bottom, -f.zNear, 1.0);
    glm::vec3 up                = glm::vec3(leftTopNear     - leftBottomNear);
    glm::vec3 right             = glm::vec3(rightBottomNear - leftBottomNear);

    //if point light is not empty

    
    for(unsigned int i = 0; i < NUM_LIGHT_TYPES; i++)
    {            

        // POINT LIGHT

        if ( i == POINT_LIGHT )
        {
            for (unsigned int j = 0; j < getNumPointLights(); j++)
            {
                glDisable(GL_BLEND); // overwrite

                if(j == 0) 
                {
                    // this is the first point light, so
                    // Draw to DirectLight-Buffer
                    glDrawBuffer(directLightAttachment);

                }
                else
                {
                    // Draw to intermediate buffer
                    glDrawBuffer(intermediateAttachment);
                }

                glUseProgram(pPointLighting);

                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, positionBuffer);
                glUniform1i(positionBufferUniform_pPointLighting, 0);    // slot 0

                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, normalBuffer);
                glUniform1i(normalBufferUniform_pPointLighting, 1);      // slot 1

                glActiveTexture(GL_TEXTURE2);
                glBindTexture(GL_TEXTURE_2D, materialBuffer);
                glUniform1i(materialBufferUniform_pPointLighting, 2);    // slot 2
                    
                glActiveTexture(GL_TEXTURE3);
                glBindTexture(GL_TEXTURE_2D, envMapGetTexture());
                glUniform1i(envMapUniform_pPointLighting, 3);            // slot 3

                glUniform3fv(lightPosUniform_pPointLighting,             1, &getPointLightPosition(j)[0]);
                glUniform3fv(IUniform_pPointLighting,                    1, &getPointLightI(j)[0]);
                glUniform1f(constantAttenuationUniform_pPointLighting,       getPointLightConstantAttenuation(j));
                glUniform1f(linearAttenuationUniform_pPointLighting,         getPointLightLinearAttenuation(j));
                glUniform1f(quadraticAttenuationUniform_pPointLighting,      getPointLightQuadraticAttenuation(j));

                glUniform3fv(eyePosUniform_pPointLighting,               1,  &mCamera->getEye()[0]);

                glUniform3fv(leftBottomNearUniform_pPointLighting,       1,  &leftBottomNear[0]);         
                glUniform3fv(upUniform_pPointLighting,                   1,  &up[0]);         
                glUniform3fv(rightUniform_pPointLighting,                1,  &right[0]);         
                    
                glUniform1f(envMapRotationAngleUniform_pPointLighting,       envMapGetRotationAngle());   
                        
                glBindVertexArray(vao_quad);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                glBindVertexArray(0);
                
                glUseProgram(0);
    
                glEnable(GL_BLEND);

                if (withPointShadows)
                {
                    glBlendFunc(GL_DST_COLOR, GL_ZERO);

                    glUseProgram(pPointShadow);

                    glUniform3fv(lightPosUniform_pPointShadow, 1, &getPointLightPosition(j)[0]);

                    glUniform1f(radiusUniform_pPointShadow, getPointLightRadius(j)); // light radius

                    glUniform2fv(invShadowMapSizeUniform_pPointShadow, 1, &getPointLightInvShadowMapSize(j)[0]);

                    for (unsigned int k=0; k<4; k++)
                    glUniformMatrix4fv(shadowViewProjMatrices_pPointShadow[k], 1, GL_FALSE, &getPointLightShadowViewProjectionMatrix(j, k)[0][0]);

                    glUniform1i(lightIndexUniform_pPointShadow, j);

                    glActiveTexture(GL_TEXTURE0);                   // slot 0
                    glBindTexture(GL_TEXTURE_2D, positionBuffer);
                    glUniform1i(positionBufferUniform_pPointShadow, 0);

                    glActiveTexture(GL_TEXTURE1);                   // slot 1
                    glBindTexture(GL_TEXTURE_2D, getPointLightShadowMap(j));
                    glUniform1i(shadowMapSamplerUniform_pPointShadow, 1);

                    glBindVertexArray(vao_quad);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                    glBindVertexArray(0);

                    glUseProgram(0);
                }
                
                if( !(j == 0 ) ) 
                {
                    // Add To DirectLight Buffer
                    glBlendFunc(GL_ONE, GL_ONE);

                    glDrawBuffer(directLightAttachment);

                    glUseProgram(screen_quad);
                    
                    glActiveTexture(GL_TEXTURE0);
                    glBindTexture(GL_TEXTURE_2D, mIntermediateBuffer);
                    glUniform1i(textureSamplerUniform_screen_quad, 0);

                    glBindVertexArray(vao_quad);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                    glBindVertexArray(0);
                }
            }
        }

        // SCENE LIGHT

        if ( i == SCENE_LIGHT)
        {
            for (unsigned int j = 0; j < getNumSceneLights(); j++)
            {
                glDisable(GL_BLEND); // overwrite

                glDrawBuffer(intermediateAttachment);

                glUseProgram(pSpotLighting);

                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, positionBuffer);
                glUniform1i(positionBufferUniform_pSpotLighting, 0);    // slot 0

                glActiveTexture(GL_TEXTURE1);
                glBindTexture(GL_TEXTURE_2D, normalBuffer);
                glUniform1i(normalBufferUniform_pSpotLighting, 1);      // slot 1

                glActiveTexture(GL_TEXTURE2);
                glBindTexture(GL_TEXTURE_2D, materialBuffer);
                glUniform1i(materialBufferUniform_pSpotLighting, 2);    // slot 2
                    
                glActiveTexture(GL_TEXTURE3);
                glBindTexture(GL_TEXTURE_2D, envMapGetTexture());
                glUniform1i(envMapUniform_pSpotLighting, 3);            // slot 3

                glUniform3fv(lightPosUniform_pSpotLighting,             1, &getSceneLightPosition(j)[0]);
                glUniform3fv(IUniform_pSpotLighting,                    1, &getSceneLightI(j)[0]);
                glUniform1f(constantAttenuationUniform_pSpotLighting,       getSceneLightConstantAttenuation(j));
                glUniform1f(quadraticAttenuationUniform_pSpotLighting,      getSceneLightQuadraticAttenuation(j));

                glUniform3fv(spotDirectionUniform_pSpotLighting,        1, &getSceneLightSceneDirection(j)[0]);
                glUniform1f(spotCosCutoffUniform_pSpotLighting,             getSceneLightCosCutoffAngle(j));
                glUniform1f(spotInnerCosCutoffUniform_pSpotLighting,        getSceneLightInnerCosCutoffAngle(j));
                glUniform1f(spotExponentUniform_pSpotLighting,              getSceneLightExponent(j));

                glUniform3fv(eyePosUniform_pSpotLighting,               1,  &mCamera->getEye()[0]);

                glUniform3fv(leftBottomNearUniform_pSpotLighting,       1,  &leftBottomNear[0]);         
                glUniform3fv(upUniform_pSpotLighting,                   1,  &up[0]);         
                glUniform3fv(rightUniform_pSpotLighting,                1,  &right[0]);         
                    
                glUniform1f(envMapRotationAngleUniform_pSpotLighting,       envMapGetRotationAngle());   

                glBindVertexArray(vao_quad);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                glBindVertexArray(0);
                
                glUseProgram(0);

                glEnable(GL_BLEND);

                if (withSpotShadows)
                {
                    glBlendFunc(GL_DST_COLOR, GL_ZERO);

                    glUseProgram(pSpotShadow);

                    glUniform1i(lowQualityUniform_pSpotShadow, false);
                    glUniform1f(shadowMapEpsUniform_pSpotShadow, mShadowEpsilon);
                    
                    // debug
                    //fprintf(gpFile, "Map Lookup Matrix\n");
                    //coutMatrixglm(getMapLookupMatrix());
                    
                    glUniformMatrix4fv(mapLookupMatrixUniform_pSpotShadow, 1, GL_FALSE, &getSceneLightMapLookupMatrix(j)[0][0]);

                    glUniformMatrix4fv(projectionMatrixUniform_pSpotShadow, 1, GL_FALSE, &glm::mat4(1.0)[0][0]);
                    glUniformMatrix4fv(modelViewMatrixUniform_pSpotShadow,  1, GL_FALSE, &glm::mat4(1.0)[0][0]);

                    glActiveTexture(GL_TEXTURE0);                       // slot 0
                    glBindTexture(GL_TEXTURE_2D, positionBuffer);
                    glUniform1i(positionBufferUniform_pSpotShadow, 0);

                    glActiveTexture(GL_TEXTURE1);                       // slot 1
                    glBindTexture(GL_TEXTURE_2D, getSceneLightShadowMap(j));
                    glUniform1i(shadowMapUniform_pSpotShadow, 1);

                    glActiveTexture(GL_TEXTURE2);                       // slot 2
                    glBindTexture(GL_TEXTURE_2D, mRandShadowSamplesTex);
                    glUniform1i(randTexUniform_pSpotShadow, 2);
                    
                    glUniform1i(randTexSizeUniform_pSpotShadow, 64);

                    glUniform2f(pixelOffsetUniform_pSpotShadow, 1.0f / mSpotShadowMapResolution,
                                                                1.0f / mSpotShadowMapResolution);

                    glBindVertexArray(vao_quad);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                    glBindVertexArray(0);
                    
                    glUseProgram(0);                    
        
                }

                // Add To DirectLight Buffer
                glBlendFunc(GL_ONE, GL_ONE);

                glDrawBuffer(directLightAttachment);

                glUseProgram(screen_quad);
                        
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, mIntermediateBuffer);
                glUniform1i(textureSamplerUniform_screen_quad, 0);

                glBindVertexArray(vao_quad);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
                glBindVertexArray(0);
            }
        }
    }
 

    glDisable(GL_BLEND);

    glDepthMask(GL_TRUE);

    glEnable(GL_DEPTH_TEST);
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glUseProgram(0);
}

//GLfloat rAngle;
/*
void drawConeGeometry()
{
	// code
	glUseProgram(pDefaultGeometry);

	GLfloat xval = 200*cos(rAngle);
	GLfloat zval = 200*sin(rAngle);

	glm::mat4 modelMatrix 		= glm::mat4(1.0);
	glm::mat4 viewMatrix  		= glm::mat4(1.0);
	
	viewMatrix		 			= mCamera->getViewMatrix();
	modelMatrix					= glm::translate(glm::mat4(1.0), glm::vec3(mSceneBoundingBoxCenter[0], mSceneBoundingBoxCenter[1], mSceneBoundingBoxCenter[2]));
	//modelMatrix					= modelMatrix * glm::translate(glm::mat4(1.0), glm::vec3(xval, 0.0f, zval));
	const GLfloat* projMatrix   = mCamera->getProjectionMatrix();
	
	glUniformMatrix4fv(modelMatrixUniform_pDefaultGeometry,			1, GL_FALSE, &modelMatrix[0][0]);
	glUniformMatrix4fv(viewMatrixUniform_pDefaultGeometry,  		1, GL_FALSE, &viewMatrix[0][0]);
	glUniformMatrix4fv(projectionMatrixUniform_pDefaultGeometry,	1, GL_FALSE, projMatrix);

	glLineWidth(1.5);

	glEnable(GL_DEPTH_TEST);

	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	drawCone();

	//glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	glUseProgram(0);

	rAngle += 0.05f;
}*/

GLvoid prepareGBuffer(GLvoid)
{
    // GBuffer
    
    glBindFramebuffer(GL_FRAMEBUFFER, fboGBuffer);

    glViewport(0, 0, mWindowWidth, mWindowHeight);
    glClearColor(100, 100, 100, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDrawBuffers(3, buffers012);

    glUseProgram(pGBuffer);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());
    glUniform1i(colorTextureSampler_pGbuffer, 0);

    glActiveTexture(GL_TEXTURE1);
    glUniform1i(diffuseTextureSampler_pGBuffer, 1);     // slot 1

    glActiveTexture(GL_TEXTURE2);
    glUniform1i(normalMapTextureSampler_pGBuffer, 2); // slot 2

    // debug
    //fprintf(gpFile, "Inverse View Matrix\n");
    //coutMatrixglm(mCamera->getInverseViewMatrix());

    //fprintf(gpFile, "Projection Matrix\n");
    //coutMatrixFloat(mCamera->getProjectionMatrix());


    glm::mat4 viewMatrix      = mCamera->getViewMatrix();
    glm::mat4 modelViewMatrix = viewMatrix * glm::mat4(1.0);


    //fprintf(gpFile, "Model View Matrix\n");
    //coutMatrixglm(modelViewMatrix);

    glUniformMatrix4fv(projectionMatrixUniform_pGBuffer,  1, GL_FALSE, mCamera->getProjectionMatrix());
    glUniformMatrix4fv(modelViewMatrixUniform_pGBuffer,   1, GL_FALSE, &modelViewMatrix[0][0]);
    glUniformMatrix4fv(inverseViewMatrixUniform_pGBuffer, 1, GL_FALSE, &mCamera->getInverseViewMatrix()[0][0]);


    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);


    // render scene
    for (int i = 0; i < MAX_OBJECTS; i++)
    {
        glBindVertexArray(models[i].vao_model);
        
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[i].vbo_model_element);

        // for each group
        for(unsigned int j = 0; j < models[i].pGroups.size(); j++)
        {
            Group currentGroup = models[i].pGroups.at(j);
            Material currentMaterial = models[i].pMaterials.at(0); // default material
            
            // for each sub group
            for (unsigned int k = 0; k < currentGroup.subGroup.size(); k++)
            {
                currentMaterial = models[i].pMaterials.at(currentGroup.subGroup.at(k).materialIndex);

                // here bind texture 1 2
                glActiveTexture(GL_TEXTURE1);
                if(currentMaterial.has_map_Kd) glBindTexture(GL_TEXTURE_2D, models[i].pTextures.at(currentMaterial.index_map_Kd).id);
                else glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());

                glActiveTexture(GL_TEXTURE2);
                if (currentMaterial.has_map_bump) glBindTexture(GL_TEXTURE_2D, models[i].pTextures.at(currentMaterial.index_map_bump).id);
                
                // draw
                glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(k).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(k).stride) * 3 * sizeof(GLuint)));
            }
        }
        glBindVertexArray(0);
    }

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // render low resolution material for spatial upsampling
    //const int s = getCurrentILBufferSize(); // get current buffer size
    // if filtering enabled
        /*glBindFramebuffer(GL_FRAMEBUFFER, fboLowRes);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mGBuffer.at(s).at(MATERIAL), 0);
        glDrawBuffer(GL_COLOR_ATTACHMENT0);

        glUseProgram(screen_quad);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, mGBuffer.at(s).at(MATERIAL));
        glUniform1i(textureSamplerUniform_screen_quad, 0);

        int div = pow(2.0f, float(s));
        glViewport(0, 0, mWindowWidth / div, mWindowHeight / div);

        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);

        glUseProgram(0);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // reset viewport
        glViewport(0, 0, mWindowWidth, mWindowHeight);*/

    // Deffered
    deferredShading(mGBuffer.at(FULL).at(POSITION),
                    mGBuffer.at(FULL).at(NORMAL),
                    mGBuffer.at(FULL).at(MATERIAL),
                    mIntermediateGBuffer,
                    fboGBuffer,
                    GL_COLOR_ATTACHMENT3,
                    GL_COLOR_ATTACHMENT4);
    
    //drawConeGeometry();
}

GLvoid prepareGBuffer(GLint width, GLint height)
{
    // GBuffer
    
    glBindFramebuffer(GL_FRAMEBUFFER, fboGBuffer);
    
    glViewport(0, 0, width, height);
    glClearColor(100, 100, 100, 0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDrawBuffers(3, buffers012);

    glUseProgram(pGBuffer);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());
    glUniform1i(colorTextureSampler_pGbuffer, 0);

    glActiveTexture(GL_TEXTURE1);
    glUniform1i(diffuseTextureSampler_pGBuffer, 1);     // slot 1

    glActiveTexture(GL_TEXTURE2);
    glUniform1i(normalMapTextureSampler_pGBuffer, 2);   // slot 2
    
    // debug
    //fprintf(gpFile, "Inverse View Matrix\n");
    //coutMatrixglm(mCamera->getInverseViewMatrix());

    //fprintf(gpFile, "Projection Matrix\n");
    //coutMatrixFloat(mCamera->getProjectionMatrix());

    glm::mat4 viewMatrix      = mCamera->getViewMatrix();
    glm::mat4 modelMatrix     = glm::mat4(1.0);	
    //modelMatrix = glm::rotate(modelMatrix, -300.0f, glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 modelViewMatrix = viewMatrix * modelMatrix;

    gAngle += 0.5f;
    if (gAngle >= 360.0f)
        gAngle = 0.0f;

    //fprintf(gpFile, "Model View Matrix\n");
    //coutMatrixglm(modelViewMatrix);
    
    glUniformMatrix4fv(projectionMatrixUniform_pGBuffer,  1, GL_FALSE, mCamera->getProjectionMatrix());
    glUniformMatrix4fv(modelViewMatrixUniform_pGBuffer,   1, GL_FALSE, &modelViewMatrix[0][0]);
    glUniformMatrix4fv(inverseViewMatrixUniform_pGBuffer, 1, GL_FALSE, &mCamera->getInverseViewMatrix()[0][0]);

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);


    // render scene
    for (int i = 0; i < MAX_OBJECTS; i++)
    {
        glBindVertexArray(models[i].vao_model);
        
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[i].vbo_model_element);

        // for each group
        for(unsigned int j = 0; j < models[i].pGroups.size(); j++)
        {
            Group currentGroup = models[i].pGroups.at(j);
            Material currentMaterial = models[i].pMaterials.at(0); // default material
            
            // for each sub group
            for (unsigned int k = 0; k < currentGroup.subGroup.size(); k++)
            {
                currentMaterial = models[i].pMaterials.at(currentGroup.subGroup.at(k).materialIndex);

                // here bind texture 1 2
                glActiveTexture(GL_TEXTURE1);
                if(currentMaterial.has_map_Kd) glBindTexture(GL_TEXTURE_2D, models[i].pTextures.at(currentMaterial.index_map_Kd).id);
                else glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());

                glActiveTexture(GL_TEXTURE2);
                if (currentMaterial.has_map_bump) glBindTexture(GL_TEXTURE_2D, models[i].pTextures.at(currentMaterial.index_map_bump).id);
                
                // draw
                glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(k).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(k).stride) * 3 * sizeof(GLuint)));
            }
        }
        glBindVertexArray(0);
    }


    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // render low resolution material for spatial upsampling
    //const int s = getCurrentILBufferSize(); // get current buffer size
    // if filtering enabled
        /*glBindFramebuffer(GL_FRAMEBUFFER, fboLowRes);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mGBuffer.at(s).at(MATERIAL), 0);
        glDrawBuffer(GL_COLOR_ATTACHMENT0);

        glUseProgram(screen_quad);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, mGBuffer.at(s).at(MATERIAL));
        glUniform1i(textureSamplerUniform_screen_quad, 0);

        int div = pow(2.0f, float(s));
        glViewport(0, 0, width / div, height / div);

        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);

        glUseProgram(0);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // reset viewport
        glViewport(0, 0, width, height);*/


    // Deffered
    deferredShading(mGBuffer.at(FULL).at(POSITION),
                    mGBuffer.at(FULL).at(NORMAL),
                    mGBuffer.at(FULL).at(MATERIAL),
                    mIntermediateGBuffer,
                    fboGBuffer,
                    GL_COLOR_ATTACHMENT3,
                    GL_COLOR_ATTACHMENT4);
}

GLvoid resizeGBuffer(GLint width, GLint height)
{
    // set camera matrix again
    cameraData.aspect  = float(width) / float(height);
	mCamera->setPerspectiveFrustum(cameraData.fovh, cameraData.aspect, cameraData.zNear, cameraData.zFar);

    // resize the textures again
    createGBufferFBO(width, height);

    // render to FBO again
    prepareGBuffer(width, height);
}

GLvoid deleteGBuffer(GLvoid)
{
    if (fboLowRes)
    {
        glDeleteFramebuffers(1, &fboLowRes);
        fboLowRes = 0;
    }

    if (fboGBuffer)
    {
        glDeleteFramebuffers(1, &fboGBuffer);
        fboGBuffer = 0;
    }

    if (glIsTexture(mGBuffer.at(FULL).at(POSITION)))
        glDeleteTextures(1, &mGBuffer.at(FULL).at(POSITION));

    if (glIsTexture(mGBuffer.at(FULL).at(NORMAL)))
        glDeleteTextures(1, &mGBuffer.at(FULL).at(NORMAL));

    if (glIsTexture(mGBuffer.at(FULL).at(MATERIAL)))
        glDeleteTextures(1, &mGBuffer.at(FULL).at(MATERIAL));
        
    if (glIsTexture(mGBuffer.at(FULL).at(DIRECTLIGHT)))
        glDeleteTextures(1, &mGBuffer.at(FULL).at(DIRECTLIGHT));

    if (glIsTexture(mIntermediateGBuffer))
        glDeleteTextures(1, &mIntermediateGBuffer);

    if (pGBuffer)
    {
		glDeleteProgram(pGBuffer);
		pGBuffer = 0;
    }

    if (pPointLighting)
    {
        glDeleteProgram(pPointLighting);
        pPointLighting = 0;
    }

    if (pPointShadow)
    {
        glDeleteProgram(pPointShadow);
        pPointShadow = 0;
    }
    
    if (pSpotLighting)
    {
        glDeleteProgram(pSpotLighting);
        pSpotLighting = 0;
    }
}

GLuint isGBufferFilled(GLvoid) { return mGBuffer.size(); };


GLuint getBuffer(Buffer b) {return mGBuffer.at(0).at(b); }
GLuint getBuffer(Buffer b, int resolutionIndex) {return mGBuffer.at(resolutionIndex).at(b); }


#endif