/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef TONEMAP_H
#define TONEMAP_H

GLuint pToneMapSimple;

GLuint samplerUniform_pToneMapSimple;
GLuint maxRadianceUniform_pToneMapSimple;
GLuint gammaExponentUniform_pToneMapSimple;
GLuint cUniform_pToneMapSimple;
GLuint logToneMapUniform_pToneMapSimple;

GLuint mInputTex;
GLuint fboTonemap;

GLfloat mSimpleMaxRadiance;
GLfloat mGammaExponent;

GLuint pQuadGamma;

GLuint samplerUniform_pQuadGamma;
GLuint gammaExponentUniform_pQuadGamma;

GLint createToneMappingShaderProgram(GLvoid)
{

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

    // Linear Tone Mapping

	GLuint vs = LoadShaders("./media/shaders/ToneMapSimple.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/ToneMapSimple.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pToneMapSimple = glCreateProgram();

	glAttachShader(pToneMapSimple, vs);
	glAttachShader(pToneMapSimple, fs);

	glBindAttribLocation(pToneMapSimple, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pToneMapSimple, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");
	
	glLinkProgram(pToneMapSimple);
	glGetProgramiv(pToneMapSimple, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pToneMapSimple, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pToneMapSimple, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Tone Map Simple Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pToneMapSimple, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pToneMapSimple, fs);
	glDeleteShader(fs);
	fs = 0;

    samplerUniform_pToneMapSimple       = glGetUniformLocation(pToneMapSimple, "Lrgb");
    maxRadianceUniform_pToneMapSimple   = glGetUniformLocation(pToneMapSimple, "maxRadiance");
    gammaExponentUniform_pToneMapSimple = glGetUniformLocation(pToneMapSimple, "gammaExponent");
    cUniform_pToneMapSimple             = glGetUniformLocation(pToneMapSimple, "c");
    logToneMapUniform_pToneMapSimple    = glGetUniformLocation(pToneMapSimple, "logToneMap");

    // Gamma Correction

	iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/QuadGamma.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	fs = LoadShaders("./media/shaders/QuadGamma.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pQuadGamma = glCreateProgram();

	glAttachShader(pQuadGamma, vs);
	glAttachShader(pQuadGamma, fs);

	glBindAttribLocation(pQuadGamma, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pQuadGamma, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");
	
	glLinkProgram(pQuadGamma);
	glGetProgramiv(pQuadGamma, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pQuadGamma, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pQuadGamma, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Quad Gamma Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pQuadGamma, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pQuadGamma, fs);
	glDeleteShader(fs);
	fs = 0;
    
    samplerUniform_pQuadGamma = glGetUniformLocation(pQuadGamma, "tex");
    gammaExponentUniform_pQuadGamma = glGetUniformLocation(pQuadGamma, "gammaExponent");

    return 0;
}

GLvoid createToneMappingFBO(GLint width, GLint height)
{
	// delete existing texture
	if (glIsTexture(mInputTex))
		glDeleteTextures(1, &mInputTex);
	
	// detach from fbo
	if (fboTonemap)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, fboTonemap);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
	}

    // create empty texture

    mInputTex = createEmpty2DTexture(width, height, GL_RGBA32F, GL_RGBA, GL_FLOAT);

    glGenFramebuffers(1, &fboTonemap);
    glBindFramebuffer(GL_FRAMEBUFFER, fboTonemap);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mInputTex, 0);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, 0, 0);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);
    
    // debug
	// error checking
	//fprintf(gpFile, "[FBO Status] ToneMap: %s\n", checkFramebufferStatus().c_str());
    
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLint PrepareToneMappingPipeline(GLvoid)
{
    // code
	int mWindowWidth  = WindowWidth;
	int mWindowHeight = WindowHeight;

    mGammaExponent 		= 2.2f;
    mSimpleMaxRadiance 	= 2.0;

    // shader program
    if (createToneMappingShaderProgram() < 0)
    {
		fprintf(gpFile, "Creating Tone Mapping Shader Program Failed. Exitting Now...\n");
		return -1;
    }

    // buffers

    // fbo
	createToneMappingFBO(mWindowWidth, mWindowHeight);

    return 0;
}

GLvoid resizeToneMap(GLint width, GLint height)
{
	createToneMappingFBO(width, height);
}

GLvoid deleteToneMap()
{
    if (fboTonemap)
    {
        glDeleteFramebuffers(1, &fboTonemap);
        fboTonemap = 0;
    }

    if (mInputTex)
    {
        glDeleteTextures(1, &mInputTex);
        mInputTex = 0;
    }

	if (pToneMapSimple)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pToneMapSimple);

		glGetProgramiv(pToneMapSimple, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			glGetAttachedShaders(pToneMapSimple, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				glDetachShader(pToneMapSimple, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pToneMapSimple);
		pToneMapSimple = 0;
		glUseProgram(0);
	}

	if (pQuadGamma)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pQuadGamma);

		glGetProgramiv(pQuadGamma, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			glGetAttachedShaders(pQuadGamma, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				glDetachShader(pQuadGamma, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pQuadGamma);
		pQuadGamma = 0;
		glUseProgram(0);
	} 
}

GLuint getInputTex(GLvoid) { return mInputTex; };

#endif TONEMAP_H