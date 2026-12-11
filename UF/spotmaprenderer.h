/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef SPOTMAP_H
#define SPOTMAP_H


unsigned int mNumPointShadowMaps;
unsigned int mPointShadowMapResolution;

GLuint fboPointLightShadowMap;

std::vector<GLuint> mPointLightShadowMaps;

GLuint pPointLightShadowMap;

GLuint positionUniform_pPointLightShadowMap;
GLuint shadowViewProjMatricesUniform_pPointLightShadowMap[4];
GLuint faceIndexUniform_pPointLightShadowMap;

unsigned int mNumSpotShadowMaps;
unsigned int mSpotShadowMapResolution;

float mOffsetFactor;
float mOffsetUnits;

GLuint fboSpotLightShadowMap;

std::vector<GLuint> mSpotLightShadowMaps;

GLuint pSpotLightShadowMap;

GLuint lightModelViewProjectionUniform_pSpotLightShadowMap;

unsigned int mNumSpotMaps;
unsigned int mSpotMapResolution;

GLuint pSpotMap;

GLuint fboMap;
std::vector<GLuint> mMapDepth;
std::vector<std::vector<GLuint>> mMap;

GLuint projectionMatrixUniform_pSpotMap;
GLuint modelMatrixUniform_pSpotMap;
GLuint viewMatrixUniform_pSpotMap;
GLuint diffuseTextureUniform_pSpotMap;
GLuint colorTextureUniform_pSpotmap;
GLuint normalMapTextureUniform_pSpotMap;
GLuint luminosityUniform_pSpotMap;
GLuint spotCosCutoffUniform_pSpotMap;
GLuint spotInnerCosCutoffUniform_pSpotMap;
GLuint spotExponentUniform_pSpotMap;
GLuint constantAttenuationUniform_pSpotMap;
GLuint quadraticAttenuation_pSpotMap;

int createPointLightShadowMapShaderProgram(void)
{
    // Shadow Map
	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength     = 0;
	GLchar *szInfoLog        = NULL;

	unsigned int vs = LoadShaders("./media/shaders/shadowMapPoint.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

    unsigned int gs = LoadShaders("./media/shaders/shadowMapPoint.gs", GL_GEOMETRY_SHADER);
    if (!gs)
    {
        return -1;
    }


	// shader program
	pPointLightShadowMap = glCreateProgram();

	glAttachShader(pPointLightShadowMap, vs);
    glAttachShader(pPointLightShadowMap, gs);

    glBindAttribLocation(pPointLightShadowMap, AMC_ATTRIBUTE_POSITION,  "vPosition");

	glLinkProgram(pPointLightShadowMap);
	glGetProgramiv(pPointLightShadowMap, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pPointLightShadowMap, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pPointLightShadowMap, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Point Light Shadow Map Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	glDetachShader(pPointLightShadowMap, vs);
	glDeleteShader(vs);
	vs = 0;
    glDetachShader(pPointLightShadowMap, gs);
    glDeleteShader(gs);
    gs = 0;


    shadowViewProjMatricesUniform_pPointLightShadowMap[0]   = glGetUniformLocation(pPointLightShadowMap, "shadowViewProjMatrices[0]");
    shadowViewProjMatricesUniform_pPointLightShadowMap[1]   = glGetUniformLocation(pPointLightShadowMap, "shadowViewProjMatrices[1]");
    shadowViewProjMatricesUniform_pPointLightShadowMap[2]   = glGetUniformLocation(pPointLightShadowMap, "shadowViewProjMatrices[2]");
    shadowViewProjMatricesUniform_pPointLightShadowMap[3]   = glGetUniformLocation(pPointLightShadowMap, "shadowViewProjMatrices[3]");

    positionUniform_pPointLightShadowMap                    = glGetUniformLocation(pPointLightShadowMap, "lightPos");

    faceIndexUniform_pPointLightShadowMap                   = glGetUniformLocation(pPointLightShadowMap, "faceIndex");

    return 0;
}

int createSpotLightShadowMapShaderProgram(void)
{
    // code

    GLint iProgramLinkStatus = 0;
    GLint iInfoLogLength     = 0;
    GLchar *szInfoLog        = NULL;

    // vertex shader
    unsigned int vs = LoadShaders("./media/shaders/shadowMapSpot.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    // fragment shader
    unsigned int fs = LoadShaders("./media/shaders/shadowMapSpot.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program
    pSpotLightShadowMap = glCreateProgram();

    glAttachShader(pSpotLightShadowMap, vs);
    glAttachShader(pSpotLightShadowMap, fs);

    // pre-linking
    glBindAttribLocation(pSpotLightShadowMap, AMC_ATTRIBUTE_POSITION, "vPosition");

    // link
    glLinkProgram(pSpotLightShadowMap);
    glGetProgramiv(pSpotLightShadowMap, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pSpotLightShadowMap, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (GLchar *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pSpotLightShadowMap, iInfoLogLength, &written, szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }
    }

    glDetachShader(pSpotLightShadowMap, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pSpotLightShadowMap, fs);
    glDeleteShader(fs);
    fs = 0;

    // post-link

    lightModelViewProjectionUniform_pSpotLightShadowMap     = glGetUniformLocation(pSpotLightShadowMap, "lightModelViewProjectionMatrix");

    return 0;
}


int createSpotMapShaderProgram(GLvoid)
{
    // code

    int iProgramLinkStatus = 0;
    int iInfoLogLength     = 0;
    char *szInfoLog        = NULL;

    unsigned int vs = LoadShaders("./media/shaders/SpotMap.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    unsigned int fs = LoadShaders("./media/shaders/SpotMap.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    pSpotMap = glCreateProgram();

    glAttachShader(pSpotMap, vs);
    glAttachShader(pSpotMap, fs);

    glBindAttribLocation(pSpotMap, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pSpotMap, AMC_ATTRIBUTE_COLORS,    "vColor");
    glBindAttribLocation(pSpotMap, AMC_ATTRIBUTE_NORMALS,   "vNormal");
    glBindAttribLocation(pSpotMap, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");
    glBindAttribLocation(pSpotMap, AMC_ATTRIBUTE_TANGENTS,  "vTangent");
    
    glLinkProgram(pSpotMap);
    glGetProgramiv(pSpotMap, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pSpotMap, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (char *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pSpotMap, iInfoLogLength, &written, szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }
    }

    glDetachShader(pSpotMap, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pSpotMap, fs);
    glDeleteShader(fs);
    fs = 0;

    // uniform locations
    projectionMatrixUniform_pSpotMap    = glGetUniformLocation(pSpotMap, "projectionMatrix");
    viewMatrixUniform_pSpotMap          = glGetUniformLocation(pSpotMap, "viewMatrix");
    modelMatrixUniform_pSpotMap         = glGetUniformLocation(pSpotMap, "modelMatrix");

    diffuseTextureUniform_pSpotMap      = glGetUniformLocation(pSpotMap, "diffuseTexture");
    colorTextureUniform_pSpotmap        = glGetUniformLocation(pSpotMap, "colorTexture");
    normalMapTextureUniform_pSpotMap    = glGetUniformLocation(pSpotMap, "normalMapTexture");

    luminosityUniform_pSpotMap          = glGetUniformLocation(pSpotMap, "I");

    spotCosCutoffUniform_pSpotMap       = glGetUniformLocation(pSpotMap, "spotCosCutoff");
    spotInnerCosCutoffUniform_pSpotMap  = glGetUniformLocation(pSpotMap, "spotInnerCosCutoff");
    spotExponentUniform_pSpotMap        = glGetUniformLocation(pSpotMap, "spotExponent");
    constantAttenuationUniform_pSpotMap = glGetUniformLocation(pSpotMap, "constantAttenuation");
    quadraticAttenuation_pSpotMap       = glGetUniformLocation(pSpotMap, "quadraticAttenuation");


    return 0;
}

void createPointShadowMapTextures(void)
{
    // code

    for (int i = 0; i < mNumPointShadowMaps; i++)
    {
        mPointLightShadowMaps.push_back(createEmpty2DTextureV2( 
                                                    mPointShadowMapResolution,
                                                    mPointShadowMapResolution,
                                                    GL_DEPTH_COMPONENT16,
                                                    GL_LINEAR,
                                                    GL_LINEAR
                                                ));
        
        setComparisonModesShadow(GL_TEXTURE_2D);
    }
}

void createPointLightShadowMapFBO(void)
{
    // code

    createPointShadowMapTextures();

    glGenFramebuffers(1, &fboPointLightShadowMap);
    glBindFramebuffer(GL_FRAMEBUFFER, fboPointLightShadowMap);

    // Mode - GL_NONE - no color buffers are written

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, mPointLightShadowMaps.front(), 0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLvoid createSpotShadowMapTextures(GLvoid)
{
    // code

    for (int i = 0; i < mNumSpotShadowMaps; i++)
    {
        mSpotLightShadowMaps.push_back(createEmpty2DTexture( 
                                                    mSpotShadowMapResolution,
                                                    mSpotShadowMapResolution,
                                                    GL_DEPTH_COMPONENT,
                                                    GL_DEPTH_COMPONENT,
                                                    GL_FLOAT,
                                                    GL_LINEAR,
                                                    GL_LINEAR 
                                                ));

        setComparisonModesShadow(GL_TEXTURE_2D);
    }
}


void createSpotLightShadowMapFBO(void)
{   
    // attach the texture to FBO depth attachment point
    createSpotShadowMapTextures();

    // depth buffer
    glGenFramebuffers(1, &fboSpotLightShadowMap);
    glBindFramebuffer(GL_FRAMEBUFFER, fboSpotLightShadowMap);

    // Mode - GL_NONE - no color buffers are written

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, mSpotLightShadowMaps.front(), 0);

    // debug
    //fprintf(gpFile, "[FBO Status] Shadow : %s\n", checkFramebufferStatus().c_str());

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void createMapTextures(void)
{
    // for n spot maps generate empty textures
    for (int i = 0; i < mNumSpotMaps; i++)
    {
        mMapDepth.push_back(createEmpty2DTexture(mSpotMapResolution,
                                                 mSpotMapResolution,
                                                 GL_DEPTH_COMPONENT,
                                                 GL_DEPTH_COMPONENT,
                                                 GL_FLOAT,
                                                 GL_LINEAR,
                                                 GL_LINEAR));
        setComparisonModesShadow(GL_TEXTURE_2D);

        std::vector<GLuint> buff;
        //MAP_POSITION, MAP_NORMAL, MAP_MATERIAL, MAP_DIRECTLIGHT

         //MAP_POSITION
        buff.push_back(createEmpty2DTexture(mSpotMapResolution, 
                                            mSpotMapResolution,
                                            GL_RGBA16F, 
                                            GL_RGBA, 
                                            GL_FLOAT,
                                            GL_NEAREST,
                                            GL_NEAREST));
        setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

        // MAP_NORMAL
        buff.push_back(createEmpty2DTexture(mSpotMapResolution, 
                                            mSpotMapResolution,
                                            GL_RGBA16F, 
                                            GL_RGBA, 
                                            GL_FLOAT,
                                            GL_NEAREST, 
                                            GL_NEAREST));
        setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

        // MAP_MATERIAL
        buff.push_back(createEmpty2DTexture(mSpotMapResolution, 
                                            mSpotMapResolution,
                                            GL_RGBA16F, 
                                            GL_RGBA, 
                                            GL_FLOAT,
                                            GL_NEAREST, 
                                            GL_NEAREST));
        setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

        // MAP_DIRECTLIGHT
        buff.push_back(createEmpty2DTexture(mSpotMapResolution, 
                                            mSpotMapResolution,
                                            GL_RGBA16F, 
                                            GL_RGBA, 
                                            GL_FLOAT,
                                            GL_LINEAR, 
                                            GL_LINEAR)); // GL_LINEAR, GL_LINEAR for Directlight
        setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

        mMap.push_back(buff);
    }
}

void createSpotMapFBO(void)
{
    // create empty textures
    createMapTextures();

    // create spot map fbo
    glGenFramebuffers(1, &fboMap);
    glBindFramebuffer(GL_FRAMEBUFFER, fboMap);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    // default attachments
    // COLOR_ATTACHMENT0 - 3rd Texture - Direct Light
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mMap.front().at(MAP_DIRECTLIGHT), 0);
    // COLOR_ATTACHMENT1 - 0th Texture - Position
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mMap.front().at(MAP_POSITION), 0);
    // DEPTH_ATTACHMENT - 
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D,  mMapDepth.front(), 0);

    // debug
    //fprintf(gpFile, "[FBO Status] Spot Maps: %s\n", checkFramebufferStatus().c_str());

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLint PrepareSpotMapRendererPipeline(GLvoid)
{
    // code

    // initialize
    mNumPointShadowMaps         = getNumPointLights();
    mPointShadowMapResolution   = POINT_SHADOWMAP_RESOLUTION;
    
    mNumSpotShadowMaps          = getNumSceneLights();
    mSpotShadowMapResolution    = SPOT_SHADOWMAP_RESOLUTION;

    mNumSpotMaps                = getNumSceneLights();
    mSpotMapResolution          = SPOTMAP_RESOLUTION;

    mOffsetFactor               = 6.1f;
    mOffsetUnits                = 1.0f;

    // point light - shadow map

    // shader program
    if (createPointLightShadowMapShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Point Light Shadow Map Shader Program Failed.Exiting Now...\n");
        return -1;
    }

    // buffers

    // fbo
    createPointLightShadowMapFBO();


    // spot light - shadow map

    // shader program
    if (createSpotLightShadowMapShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Spot Light Shader Program Failed. Exitting Now...\n");
		return -1;
    }

    // buffers

    // fbo
    createSpotLightShadowMapFBO();


    // spot map

    // shader program
    if (createSpotMapShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Spot Map Shader Program Failed. Exitting Now...\n");
        return -1;
    }

    // buffers

    // fbo
    createSpotMapFBO();

    return 0;    
}


void createPointLightShadowMap(unsigned int index)
{
    // code

    glBindFramebuffer(GL_FRAMEBUFFER, fboPointLightShadowMap);
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, mPointLightShadowMaps.at(index), 0);
    
    glUseProgram(pPointLightShadowMap);

    glDisable(GL_FRAMEBUFFER_SRGB);

    glClear(GL_DEPTH_BUFFER_BIT);
    
    glViewport(0, 0, POINT_SHADOWMAP_RESOLUTION, POINT_SHADOWMAP_RESOLUTION);
    
    
    glEnable(GL_DEPTH_TEST);

    glDepthFunc(GL_LEQUAL);

    glDepthMask(GL_TRUE);

    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);

    glEnable(GL_POLYGON_OFFSET_FILL);
    //glPolygonOffset(0.1f, 10.5f);
    glPolygonOffset(3.5f, 0.0f);

    for(unsigned int i=0; i<MAX_NUM_CLIP_PLANES; i++)
    {
        if(i < 3)
        {
            glEnable(GL_CLIP_PLANE0+i);
        }
        else
        {
            glDisable(GL_CLIP_PLANE0+i);
        }
    }
    
    // debug
    //fprintf(gpFile, "Light Position x - %f\n", getPointLightPosition(index).x);
    //fprintf(gpFile, "Light Position y - %f\n", getPointLightPosition(index).y);
    //fprintf(gpFile, "Light Position z - %f\n", getPointLightPosition(index).z);

    glUniform3fv(positionUniform_pPointLightShadowMap, 1, &getPointLightPosition(index)[0]);
    

    // render scene
    for (int i = 0; i < MAX_OBJECTS; i++)
    {
        glBindVertexArray(models[i].vao_model);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[i].vbo_model_element);

        for(unsigned int j = 0; j < models[i].pGroups.size(); j++)
        {
            Group currentGroup = models[i].pGroups.at(j);

            for (unsigned int k = 0; k < currentGroup.subGroup.size(); k++)
            {
                // debug
                //fprintf(gpFile, "\n");
                //fprintf(gpFile, "------------------------------------------------\n");
                //fprintf(gpFile, "Light Shadow View Projection Matrix-\n");
                //fprintf(gpFile, "------------------------------------------------\n");

                for(unsigned int l=0; l<4; l++)
                {
                    glUniform1i(faceIndexUniform_pPointLightShadowMap, l);

                    // debug
                    //fprintf(gpFile, "Face Index - %d\n", l);
                    //coutMatrixglm(getPointLightShadowViewProjTexMatrices(index, l));

                    glUniformMatrix4fv(shadowViewProjMatricesUniform_pPointLightShadowMap[l], 1, GL_FALSE, &getPointLightShadowViewProjectionMatrix(index, l)[0][0]);

                    glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(k).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(k).stride) * 3 * sizeof(unsigned int)));
                }

                // debug
                //fprintf(gpFile, "------------------------------------------------\n");
                //fprintf(gpFile, "\n");
            }
        }

        glBindVertexArray(0);
    }

    //glDisable(GL_DEPTH_TEST);

    //glDepthMask(GL_FALSE);

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


void createSpotLightShadowMap(unsigned int index)
{
    // code

    glBindFramebuffer(GL_FRAMEBUFFER, fboSpotLightShadowMap);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, mSpotLightShadowMaps.at(index), 0);

    glUseProgram(pSpotLightShadowMap);

    // viewport
    glViewport(0, 0, mSpotShadowMapResolution, mSpotShadowMapResolution);
    glClear(GL_DEPTH_BUFFER_BIT);

    //fprintf(gpFile, "Spot Light Projection Matrix\n");
    //coutMatrixglm(getSceneLightProjectionMatrix());

    //fprintf(gpFile, "Spot Light View Matrix\n");
    //coutMatrixglm(getSceneLightViewMatrix());
    
    glm::mat4 lightProjectionMatrix = getSceneLightProjectionMatrix(index);
    glm::mat4 lightViewMatrix       = getSceneLightViewMatrix(index);
    glm::mat4 modelMatrix           = glm::mat4(1.0);
    
    glm::mat4 lightModelViewProjectionMatrix = 
                                            lightProjectionMatrix * 
                                            lightViewMatrix *
                                            modelMatrix;

    glUniformMatrix4fv(lightModelViewProjectionUniform_pSpotLightShadowMap, 1, GL_FALSE, &lightModelViewProjectionMatrix[0][0]);

    // enable offsets
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(mOffsetFactor, mOffsetUnits);
    
    // disable color rendering, we only want to write to the Z-Buffer
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_TRUE); // enable depth writing

    glEnable(GL_DEPTH_TEST);

    // render scene
    for (int i = 0; i < MAX_OBJECTS; i++)
    {
        glBindVertexArray(models[i].vao_model);
        
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[i].vbo_model_element);

        // for each group
        for(unsigned int j = 0; j < models[i].pGroups.size(); j++)
        {
            Group currentGroup = models[i].pGroups.at(j);

            // for each sub group
            for (unsigned int k = 0; k < currentGroup.subGroup.size(); k++)
            {
                // draw
                glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(k).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(k).stride) * 3 * sizeof(GLuint)));
            }
        }
        glBindVertexArray(0);
    }


    glDisable(GL_DEPTH_TEST);

    // Enable color
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    // deactivate offsetting
    glDisable(GL_POLYGON_OFFSET_FILL);

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
} 


void createSpotMap(unsigned int index)
{
    glBindFramebuffer(GL_FRAMEBUFFER, fboMap);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mMap.at(index).at(MAP_DIRECTLIGHT), 0); // direct light
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, mMap.at(index).at(MAP_POSITION),    0); // position
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT2, GL_TEXTURE_2D, mMap.at(index).at(MAP_NORMAL),      0); // normal
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT3, GL_TEXTURE_2D, mMap.at(index).at(MAP_MATERIAL),    0); // material
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,  GL_TEXTURE_2D, mMapDepth.at(index), 0); // depth

    glDrawBuffers(4, buffers0123);
    
    glViewport(0, 0, mSpotMapResolution, mSpotMapResolution);
    glClearColor(0.10f, 0.10f, 0.10f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(pSpotMap);

    glm::mat4 modelMatrix = glm::mat4(1.0f);

    glUniformMatrix4fv(projectionMatrixUniform_pSpotMap, 1, GL_FALSE, &getSceneLightProjectionMatrix(index)[0][0]); // light's projection matrix
    glUniformMatrix4fv(modelMatrixUniform_pSpotMap,      1, GL_FALSE, &modelMatrix[0][0]);               
    glUniformMatrix4fv(viewMatrixUniform_pSpotMap,       1, GL_FALSE, &getSceneLightViewMatrix(index)[0][0]);       // light's views matrix


    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, createWhitePixelTexture());
    glUniform1i(diffuseTextureUniform_pSpotMap, 0);

    glActiveTexture(GL_TEXTURE1);
    glUniform1i(colorTextureUniform_pSpotmap, 1);

    glActiveTexture(GL_TEXTURE2);
    glUniform1i(normalMapTextureUniform_pSpotMap, 2);

    glUniform3fv(luminosityUniform_pSpotMap, 1,      &getSceneLightI(index)[0]);
    glUniform1f(constantAttenuationUniform_pSpotMap, getSceneLightConstantAttenuation(index));
    glUniform1f(quadraticAttenuation_pSpotMap,       getSceneLightQuadraticAttenuation(index));
    glUniform1f(spotCosCutoffUniform_pSpotMap,       getSceneLightCosCutoffAngle(index));
    glUniform1f(spotInnerCosCutoffUniform_pSpotMap,  getSceneLightInnerCosCutoffAngle(index));
    glUniform1f(spotExponentUniform_pSpotMap,        getSceneLightExponent(index));


    glEnable(GL_DEPTH_TEST);
    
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

    glDisable(GL_DEPTH_TEST);

    glUseProgram(0);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void prepareSpotMap(LIGHT_TYPE LTYPE)
{
    // code

    if (LTYPE == POINT_LIGHT)
    {
        TimerQueryBeginQuery(POINT_SHADOW_MAP_QUERY);

        // for n point lights
        for (int i = 0; i < getNumPointLights(); i++)
        {
            // create point shadow maps
            createPointLightShadowMap(i);
        }
        TimerQueryEndQuery(POINT_SHADOW_MAP_QUERY);
    }

    if (LTYPE == SCENE_LIGHT)
    {
        TimerQueryBeginQuery(SPOT_SHADOW_MAP_QUERY);
            // for n spot lights
            for (int i = 0; i < getNumSceneLights(); i++)
            {
                // debug
                //fprintf(gpFile, "SpotMap - Spot Light Index - %d\n", i);

                // create spot shadow maps
                createSpotLightShadowMap(i);
            }
        TimerQueryEndQuery(SPOT_SHADOW_MAP_QUERY);

        TimerQueryBeginQuery(SPOTMAP_QUERY);

            // for n spot lights
            for (int i = 0; i < getNumSceneLights(); i++)
            {
                // create spot maps
                createSpotMap(i);
            }
        TimerQueryEndQuery(SPOTMAP_QUERY);
    }

    if (LTYPE == BOTH)
    {
        TimerQueryBeginQuery(POINT_SHADOW_MAP_QUERY);

        // for n point lights
        for (int i = 0; i < getNumPointLights(); i++)
        {
            // create point shadow maps
            createPointLightShadowMap(i);
        }
        TimerQueryEndQuery(POINT_SHADOW_MAP_QUERY);

        TimerQueryBeginQuery(SPOT_SHADOW_MAP_QUERY);
            // for n spot lights
            for (int i = 0; i < getNumSceneLights(); i++)
            {
                // debug
                //fprintf(gpFile, "SpotMap - Spot Light Index - %d\n", i);

                // create spot shadow maps
                createSpotLightShadowMap(i);
            }
        TimerQueryEndQuery(SPOT_SHADOW_MAP_QUERY);

        TimerQueryBeginQuery(SPOTMAP_QUERY);

            // for n spot lights
            for (int i = 0; i < getNumSceneLights(); i++)
            {
                // create spot maps
                createSpotMap(i);
            }
        TimerQueryEndQuery(SPOTMAP_QUERY);
    }
}


void addPointLight(void)
{
    mNumPointShadowMaps++;

    mPointLightShadowMaps.push_back(createEmpty2DTextureV2( 
        mPointShadowMapResolution,
        mPointShadowMapResolution,
        GL_DEPTH_COMPONENT16,
        GL_LINEAR,
        GL_LINEAR));
    setComparisonModesShadow(GL_TEXTURE_2D);
}

void addSpotLight(void)
{
    mNumSpotShadowMaps++;

    mSpotLightShadowMaps.push_back(createEmpty2DTexture(
        mSpotShadowMapResolution, 
        mSpotShadowMapResolution,
        GL_DEPTH_COMPONENT, GL_DEPTH_COMPONENT, GL_FLOAT,
        GL_LINEAR, GL_LINEAR));
    setComparisonModesShadow(GL_TEXTURE_2D);

    
    mNumSpotMaps++;

    mMapDepth.push_back(createEmpty2DTexture(mSpotMapResolution, mSpotMapResolution,
      GL_DEPTH_COMPONENT, GL_DEPTH_COMPONENT, GL_FLOAT,
      GL_LINEAR, GL_LINEAR));
    setComparisonModesShadow(GL_TEXTURE_2D);

    std::vector<GLuint> buff;
    // MAP_POSITION, MAP_NORMAL, MAP_MATERIAL, MAP_DIRECTLIGHT

    buff.push_back(createEmpty2DTexture(mSpotMapResolution, mSpotMapResolution,
        GL_RGBA16F, GL_RGBA, GL_FLOAT,
        GL_NEAREST, GL_NEAREST));
    setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

    buff.push_back(createEmpty2DTexture(mSpotMapResolution, mSpotMapResolution,
        GL_RGBA16F, GL_RGBA, GL_FLOAT,
        GL_NEAREST, GL_NEAREST));
    setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);

    buff.push_back(createEmpty2DTexture(mSpotMapResolution, mSpotMapResolution,
        GL_RGBA16F, GL_RGBA, GL_FLOAT,
        GL_NEAREST, GL_NEAREST));
    setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);
    
    buff.push_back(createEmpty2DTexture(mSpotMapResolution, mSpotMapResolution,
        GL_RGBA16F, GL_RGBA, GL_FLOAT,
        GL_LINEAR, GL_LINEAR)); // or GL_LINEAR, GL_LINEAR for Directlight
    setClampToBorder(GL_TEXTURE_2D, 0, 0, 0, 1);
    
    mMap.push_back(buff);
}

void deletePointLight(unsigned int index)
{
    mNumPointShadowMaps--;

    glDeleteTextures(1, &mPointLightShadowMaps.at(index));
    mPointLightShadowMaps.erase(mPointLightShadowMaps.begin() + index);
}

void deleteSpotLight(unsigned int index)
{
    mNumSpotShadowMaps--;

    glDeleteTextures(1, &mSpotLightShadowMaps.at(index));
    mSpotLightShadowMaps.erase(mSpotLightShadowMaps.begin() + index);

    mNumSpotMaps--;

    glDeleteTextures(1, &mMapDepth.at(index));
    mMapDepth.erase(mMapDepth.begin() + index);

 
    glDeleteTextures(1, &mMap.at(index).at(MAP_POSITION));

    glDeleteTextures(1, &mMap.at(index).at(MAP_NORMAL));
 
    glDeleteTextures(1, &mMap.at(index).at(MAP_MATERIAL));

    glDeleteTextures(1, &mMap.at(index).at(MAP_DIRECTLIGHT));

    
    mMap.erase(mMap.begin() + index);
}

void deleteSpotMap(void)
{
    // code

    if (fboPointLightShadowMap)
    {
        glDeleteFramebuffers(1, &fboPointLightShadowMap);
        fboPointLightShadowMap = 0;
    }

    if (fboSpotLightShadowMap)
    {
        glDeleteFramebuffers(1, &fboSpotLightShadowMap);
        fboSpotLightShadowMap = 0;
    }

    if (fboMap)
    {
        glDeleteFramebuffers(1, &fboMap);
        fboMap = 0;
    }

    for (int i = 0; i < mNumPointShadowMaps; i++)
    {
        if (mPointLightShadowMaps.at(i))
        {
            glDeleteTextures(1, &mPointLightShadowMaps.at(i));
            mPointLightShadowMaps.at(i) = 0;
        }

        mPointLightShadowMaps.clear();
    }

    for (int i = 0; i < mNumSpotShadowMaps; i++)
    {
        if (mSpotLightShadowMaps.at(i))
        {
            glDeleteTextures(1, &mSpotLightShadowMaps.at(i));
            mSpotLightShadowMaps.at(i) = 0;
        }

        mSpotLightShadowMaps.clear();
    }

    for (int i = 0; i < mNumSpotMaps; i++)
    {
        if (mMapDepth.at(i))
        {
           glDeleteTextures(1, &mMapDepth.at(i));
           mMapDepth.at(i) = 0;
        }

        mMapDepth.clear();


        //MAP_POSITION, MAP_NORMAL, MAP_MATERIAL, MAP_DIRECTLIGHT

        if (mMap.at(i).at(MAP_POSITION))
        {
            glDeleteTextures(1, &mMap.at(i).at(MAP_POSITION));
            mMap.at(i).at(MAP_POSITION) = 0;
        }

        if (mMap.at(i).at(MAP_NORMAL))
        {
            glDeleteTextures(1, &mMap.at(i).at(MAP_NORMAL));
            mMap.at(i).at(MAP_NORMAL) = 0;
        }

        if (mMap.at(i).at(MAP_MATERIAL))
        {
            glDeleteTextures(1, &mMap.at(i).at(MAP_MATERIAL));
            mMap.at(i).at(MAP_MATERIAL) = 0;
        }

        if (mMap.at(i).at(MAP_DIRECTLIGHT))
        {
            glDeleteTextures(1, &mMap.at(i).at(MAP_DIRECTLIGHT));
            mMap.at(i).at(MAP_DIRECTLIGHT) = 0;
        }

        mMap.erase(mMap.begin() + i);
    }   

    if (pPointLightShadowMap)
    {
        glDeleteProgram(pPointLightShadowMap);
        pPointLightShadowMap = 0;
    }

    if (pSpotLightShadowMap)
    {
        glDeleteProgram(pSpotLightShadowMap);
        pSpotLightShadowMap = 0;
    }

    if (pSpotMap)
    {
        glDeleteProgram(pSpotMap);
        pSpotMap = 0;
    }
}

GLuint getPointLightShadowMap(unsigned int index) { return mPointLightShadowMaps.at(index); }

GLuint getSceneLightShadowMap(unsigned int index)  { return mSpotLightShadowMaps.at(index); }

GLuint getSpotMap(SpotBuffer buffer, int index)   { return mMap.at(index).at(buffer); }


#endif