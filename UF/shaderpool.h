/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef SHADERPOOL_H
#define SHADERPOOL_H

GLuint pWriteContrib;
GLuint contribUniform_pWriteContrib;
GLuint samplerUniform_pWriteContrib;

GLuint pQuadCombine;
GLuint directLightBufferUniform_pQuadCombine;
GLuint indirectLightBufferUniform_pQuadCombine;
GLuint materialBufferUniform_pQuadCombine;
GLuint positionBufferUniform_pQuadCombine;
GLuint addDirectLightUniform_pQuadCombine;
GLuint scaleLdirUniform_pQuadCombine;
GLuint scaleILUniform_pQuadCombine;

GLuint pSphere;
GLuint samplerUniform_pSphere;
GLuint projectionMatrixUniform_pSphere;
GLuint modelMatrixUniform_pSphere;
GLuint viewMatrixUniform_pSphere;

GLuint pDefaultGeometry;
GLuint projectionMatrixUniform_pDefaultGeometry;
GLuint modelMatrixUniform_pDefaultGeometry;
GLuint viewMatrixUniform_pDefaultGeometry;

GLuint pPassThrough;

GLint CreateWriteContribShaderProgram(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/Screen-Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/WriteContrib.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}


	pWriteContrib = glCreateProgram();

	glAttachShader(pWriteContrib, vs);
	glAttachShader(pWriteContrib, fs);


	glBindAttribLocation(pWriteContrib, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pWriteContrib, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");

	glLinkProgram(pWriteContrib);
	glGetProgramiv(pWriteContrib, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pWriteContrib, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pWriteContrib, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Write Contrib Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pWriteContrib, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pWriteContrib, fs);
	glDeleteShader(fs);
	fs = 0;

	contribUniform_pWriteContrib = glGetUniformLocation(pWriteContrib, "contrib");
	samplerUniform_pWriteContrib = glGetUniformLocation(pWriteContrib, "tex");

    
    return 0;
}

GLint CreateQuadCombineShaderProgram(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/Screen-Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/QuadCombine.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	pQuadCombine = glCreateProgram();

	glAttachShader(pQuadCombine, vs);
	glAttachShader(pQuadCombine, fs);

	glBindAttribLocation(pQuadCombine, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pQuadCombine, AMC_ATTRIBUTE_TEXCOORD0, 	"vTexcoord");

	glLinkProgram(pQuadCombine);
	glGetProgramiv(pQuadCombine, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pQuadCombine, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pQuadCombine, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Quad Combine Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pQuadCombine, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pQuadCombine, fs);
	glDeleteShader(fs);
	fs = 0;

	directLightBufferUniform_pQuadCombine 	= glGetUniformLocation(pQuadCombine, "directLightBuffer");
	indirectLightBufferUniform_pQuadCombine = glGetUniformLocation(pQuadCombine, "indirectLightBuffer");
	materialBufferUniform_pQuadCombine		= glGetUniformLocation(pQuadCombine, "materialBuffer");
	positionBufferUniform_pQuadCombine		= glGetUniformLocation(pQuadCombine, "positionBuffer");
	
	addDirectLightUniform_pQuadCombine		= glGetUniformLocation(pQuadCombine, "addDirectLight");
	scaleLdirUniform_pQuadCombine			= glGetUniformLocation(pQuadCombine, "scaleLdir");
	scaleILUniform_pQuadCombine				= glGetUniformLocation(pQuadCombine, "scaleIL");

    return 0;
}

GLint CreateSphereShaderProgram(GLvoid)
{
	// code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/Sphere.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/Sphere.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}

	pSphere = glCreateProgram();

	glAttachShader(pSphere, vs);
	glAttachShader(pSphere, fs);

	glBindAttribLocation(pSphere, AMC_ATTRIBUTE_POSITION,  "vPosition");
	glBindAttribLocation(pSphere, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

	glLinkProgram(pSphere);
	glGetProgramiv(pSphere, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pSphere, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pSphere, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Sphere Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	glDetachShader(pSphere, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pSphere, fs);
	glDeleteShader(fs);
	fs = 0;

	samplerUniform_pSphere 			= glGetUniformLocation(pSphere, "texSampler");

	projectionMatrixUniform_pSphere = glGetUniformLocation(pSphere, "projectionMatrix");
	modelMatrixUniform_pSphere		= glGetUniformLocation(pSphere, "modelMatrix");
	viewMatrixUniform_pSphere		= glGetUniformLocation(pSphere, "viewMatrix");

	return 0;
}

GLint CreateDefaultGeometryShaderProgram(GLvoid)
{
	// code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/DefaultGeometry.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/DefaultGeometry.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}

	pDefaultGeometry = glCreateProgram();

	glAttachShader(pDefaultGeometry, vs);
	glAttachShader(pDefaultGeometry, fs);

	glBindAttribLocation(pDefaultGeometry, AMC_ATTRIBUTE_POSITION,  "vPosition");

	glLinkProgram(pDefaultGeometry);
	glGetProgramiv(pDefaultGeometry, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pDefaultGeometry, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pDefaultGeometry, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Default Geometry Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	glDetachShader(pDefaultGeometry, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pDefaultGeometry, fs);
	glDeleteShader(fs);
	fs = 0;

	projectionMatrixUniform_pDefaultGeometry = glGetUniformLocation(pDefaultGeometry, "projectionMatrix");
	modelMatrixUniform_pDefaultGeometry		 = glGetUniformLocation(pDefaultGeometry, "modelMatrix");
	viewMatrixUniform_pDefaultGeometry		 = glGetUniformLocation(pDefaultGeometry, "viewMatrix");

	return 0;
}

int CreatePassThroughShaderProgram(void)
{
	// code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	unsigned int vs = LoadShaders("./media/shaders/PassThrough.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	unsigned int fs = LoadShaders("./media/shaders/PassThrough.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}

	pPassThrough = glCreateProgram();

	glAttachShader(pPassThrough, vs);
	glAttachShader(pPassThrough, fs);

	glBindAttribLocation(pPassThrough, AMC_ATTRIBUTE_POSITION, 	 "vPosition");
	glBindAttribLocation(pPassThrough, AMC_ATTRIBUTE_TEXCOORD0,  "vTexcoord");

	glLinkProgram(pPassThrough);
	glGetProgramiv(pPassThrough, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pPassThrough, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pPassThrough, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Pass Through Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	glDetachShader(pPassThrough, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pPassThrough, fs);
	glDeleteShader(fs);
	fs = 0;

	return 0;
}


GLint PrepareShaderPoolPipeline(GLvoid)
{	
	// create program
	if (CreateWriteContribShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Write Contrib Shader Program Failed. Exitting Now...\n");
		return -1;  
	}

	if (CreateQuadCombineShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Write Contrib Shader Program Failed. Exitting Now...\n");
		return -1;  
	}

	if (CreateSphereShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Sphere Shader Program Failed. Exitting Now...\n");
		return -1;
	}

	if (CreateDefaultGeometryShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Default Geometry Shader Program Failed. Exitting Now...\n");
		return -1;	
	}

	if (CreatePassThroughShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Pass Through Shader Program Failed. Exitting Now...\n");
		return -1;
	}

	// create buffers

	// create fbo

	
	return 0;
}

GLvoid deleteShaderPool(GLvoid)
{
	if (pWriteContrib)
	{
		glDeleteProgram(pWriteContrib);
		pWriteContrib = 0;
	}

	if (pQuadCombine)
	{
		glDeleteProgram(pQuadCombine);
		pQuadCombine = 0;
	}

	if (pSphere)
	{
		glDeleteProgram(pSphere);
		pSphere = 0;
	}

	if (pDefaultGeometry)
	{
		glDeleteProgram(pDefaultGeometry);
		pDefaultGeometry = 0;
	}

	if (pPassThrough)
	{
		glDeleteProgram(pPassThrough);
		pPassThrough = 0;
	}
}

#endif