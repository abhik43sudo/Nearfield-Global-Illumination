/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef QUAD_H
#define QUAD_H

GLuint quad;

GLuint modelMatrixUniform_quad;
GLuint viewMatrixUniform_quad;
GLuint projectionMatrixUniform_quad;

GLuint textureSamplerUniform_quad;

GLuint vao_quad;
GLuint vbo_position_quad;
GLuint vbo_texture_quad;

GLuint screen_quad;

GLuint textureSamplerUniform_screen_quad;

GLint createQuadShaderProgram(void)
{

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/Quad.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}


	quad = glCreateProgram();

	glAttachShader(quad, vs);
	glAttachShader(quad, fs);

	glBindAttribLocation(quad, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(quad, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");

	glLinkProgram(quad);
	glGetProgramiv(quad, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(quad, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(quad, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}


	projectionMatrixUniform_quad 	= glGetUniformLocation(quad, "projectionMatrix");
	modelMatrixUniform_quad      	= glGetUniformLocation(quad, "modelMatrix");
	viewMatrixUniform_quad       	= glGetUniformLocation(quad, "viewMatrix");
	
	textureSamplerUniform_quad		= glGetUniformLocation(quad, "tex");


	// SCREEN-FIT quad

	iProgramLinkStatus = 0;
	iInfoLogLength = 0;
	szInfoLog = NULL;

	vs = LoadShaders("./media/shaders/Screen-Quad.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}


	screen_quad = glCreateProgram();

	glAttachShader(screen_quad, vs);
	glAttachShader(screen_quad, fs); // using same shader

	glBindAttribLocation(screen_quad, AMC_ATTRIBUTE_POSITION, 	"vPosition");
	glBindAttribLocation(screen_quad, AMC_ATTRIBUTE_TEXCOORD0, 	"vTexcoord");

	glLinkProgram(screen_quad);
	glGetProgramiv(screen_quad, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(screen_quad, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(screen_quad, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return -1;
			}
		}
	}

	
	textureSamplerUniform_screen_quad		= glGetUniformLocation(screen_quad, "tex");



	glDetachShader(screen_quad, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(screen_quad, fs);
	glDeleteShader(fs);
	fs = 0;

	glDetachShader(quad, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(quad, fs);
	glDeleteShader(fs);
	fs = 0;

    return 0;
}

void prepareQuad(void)
{
	


	// debug
    // fprintf(gpFile, "Exitting prepareQuad(void)\n");
}

void createQuadBuffers(void)
{
	// debug
    // fprintf(gpFile, "Entering prepareQuad(void)\n");

	// QUAD
	const GLfloat QuadVertices[] = { 
										1.0f,  1.0f,  0.0f,
									   -1.0f,  1.0f,  0.0f,
									   -1.0f, -1.0f,  0.0f,
										1.0f, -1.0f,  0.0f
									};

	const GLfloat QuadTexCoords[] = {
										1.0f, 1.0f,
										0.0f, 1.0f,
										0.0f, 0.0f,
										1.0f, 0.0f
									};

	// create vao_quad //
	glGenVertexArrays(1, &vao_quad);
	glBindVertexArray(vao_quad);
	
	// position
	glGenBuffers(1, &vbo_position_quad);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_position_quad);
	glBufferData(GL_ARRAY_BUFFER, sizeof(QuadVertices), QuadVertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// texture
	glGenBuffers(1, &vbo_texture_quad);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_texture_quad);
	glBufferData(GL_ARRAY_BUFFER, sizeof(QuadTexCoords), QuadTexCoords, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	glBindVertexArray(0);
}

GLint PrepareQuadPipeline(void)
{	
	// shader program
	if (createQuadShaderProgram() < 0)
	{
		//debug
		fprintf(gpFile, "Creating Quad Shader Failed.Exitting Now...\n");
		return -1;
	}

	// buffers
	createQuadBuffers();

	// fbo


	return 0;
}

void deleteQuad(void)
{
	// debug
    // fprintf(gpFile, "Entering deleteQuad(void)\n");

	if (vao_quad)
	{
		glDeleteVertexArrays(1, &vao_quad);
		vao_quad = 0;
	}

	if (vbo_position_quad)
	{
		glDeleteBuffers(1, &vbo_position_quad);
		vbo_position_quad = 0;
	}

	if (vbo_texture_quad)
	{
		glDeleteBuffers(1, &vbo_texture_quad);
		vbo_texture_quad = 0;
	}

   	if (quad)
	{	
		glDeleteProgram(quad);
		quad = 0;
    }

   	if (screen_quad)
	{
		glDeleteProgram(screen_quad);
		screen_quad = 0;
    }

	// debug
    // fprintf(gpFile, "Exitting deleteQuad(void)\n");
}

#endif