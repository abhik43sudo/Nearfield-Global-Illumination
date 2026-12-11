/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */

#ifndef DEPTHVISUALIZATION_H
#define DEPTHVISUALIZATION_H

GLuint pDepthView;

GLuint samplerUniform_pDethView;

GLuint vao_depth_view;
GLuint vbo_depth_view_position;
GLuint vbo_depth_view_texture;

GLint createDepthViewShaderProgram(void)
{
    // code

    GLint iProgramLinkStatus = 0;
    GLint iInfoLogLength     = 0;
    GLchar *szInfoLog        = NULL;

    // vertex shader
    GLuint vs = LoadShaders("./media/shaders/DepthView.vs", GL_VERTEX_SHADER);
    if (!vs)
    {
        return -1;
    }

    // fragment shader
    GLuint fs = LoadShaders("./media/shaders/DepthView.fs", GL_FRAGMENT_SHADER);
    if (!fs)
    {
        return -1;
    }

    // shader program
    pDepthView = glCreateProgram();

    glAttachShader(pDepthView, vs);
    glAttachShader(pDepthView, fs);

    // pre-linking
    glBindAttribLocation(pDepthView, AMC_ATTRIBUTE_POSITION,  "vPosition");
    glBindAttribLocation(pDepthView, AMC_ATTRIBUTE_TEXCOORD0, "vTexcoord");

    // link
    glLinkProgram(pDepthView);
    glGetProgramiv(pDepthView, GL_LINK_STATUS, &iProgramLinkStatus);
    if (iProgramLinkStatus == GL_FALSE)
    {
        glGetProgramiv(pDepthView, GL_INFO_LOG_LENGTH, &iInfoLogLength);
        if (iInfoLogLength > 0)
        {
            szInfoLog = (GLchar *)malloc(iInfoLogLength);
            if (szInfoLog != NULL)
            {
                GLsizei written;
                glGetProgramInfoLog(pDepthView, iInfoLogLength, &written, szInfoLog);
                free(szInfoLog);
                return -1;
            }
        }
    }

    glDetachShader(pDepthView, vs);
    glDeleteShader(vs);
    vs = 0;
    glDetachShader(pDepthView, fs);
    glDeleteShader(fs);
    fs = 0;

    // post-link

    samplerUniform_pDethView = glGetUniformLocation(pDepthView, "tex_sampler");

    return 0;
}

GLvoid createDepthQuadBuffers(void)
{
	// Quad
	const GLfloat quad_vertices[] =
	{	
		1.0f,  1.0f,  0.0f,
	   -1.0f,  1.0f,  0.0f,
	   -1.0f, -1.0f,  0.0f,
        1.0f, -1.0f,  0.0f
	};

	const GLfloat quad_texcoords[] =
	{ 
		1.0f, 1.0f,
		0.0f, 1.0f,
		0.0f, 0.0f,
		1.0f, 0.0f
	};

	glGenVertexArrays(1, &vao_depth_view);
	glBindVertexArray(vao_depth_view);

	glGenBuffers(1, &vbo_depth_view_position);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_depth_view_position);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	//texture
	glGenBuffers(1, &vbo_depth_view_texture);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_depth_view_texture);
	glBufferData(GL_ARRAY_BUFFER, sizeof(quad_texcoords), quad_texcoords, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

GLint PrepareDepthVisualizationPipeline(void)
{
    // code

    // shader program
    if (createDepthViewShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Depth View Shader Program Failed. Exitting Now...\n");
		return -1;
    }

    // buffers
    createDepthQuadBuffers();

    // fbo

    return 0;    
}

GLvoid deleteDepthVisualization(GLvoid)
{
    if (vao_depth_view)
    {
        glDeleteVertexArrays(1, &vao_depth_view);
        vao_depth_view = 0;
    }

    if (vbo_depth_view_position)
    {
        glDeleteBuffers(1, &vbo_depth_view_position);
        vbo_depth_view_position = 0;
    }

    if (vbo_depth_view_texture)
    {
        glDeleteBuffers(1, &vbo_depth_view_texture);
        vbo_depth_view_texture = 0;
    }

	// safe Release //
	if (pDepthView)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pDepthView);

		// ask pDepthView how many shaders are attached to you
		glGetProgramiv(pDepthView, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pDepthView, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pDepthView, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pDepthView);
		pDepthView = 0;
		glUseProgram(0);
	} // end if block of pDepthView//


}

#endif