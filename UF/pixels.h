/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef PIXELS_H
#define PIXELS_H

GLuint pPixels;

GLuint modelMatrixUniform_pPixels;
GLuint viewMatrixUniform_pPixels;
GLuint projectionMatrixUniform_pPixels;

GLint createPixelShaderProgram(void)
{
    // code

    // debug
    //fprintf(gpFile, "Entering createPixelShaderProgram()\n");

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	// VERTEX SHADER 
	GLuint vs = LoadShaders("./media/shaders/Pixels.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return -1;
	}

	// FRAGMENT SHADER
	GLuint fs = LoadShaders("./media/shaders/Pixels.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return -1;
	}

	// SHADER PROGRAM 

	pPixels = glCreateProgram();

	glAttachShader(pPixels, vs);
	glAttachShader(pPixels, fs);

	glBindAttribLocation(pPixels, AMC_ATTRIBUTE_POSITION, 		"vPosition");

	glLinkProgram(pPixels);
	glGetProgramiv(pPixels, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pPixels, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pPixels, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Pixel Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pPixels, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pPixels, fs);
	glDeleteShader(fs);
	fs = 0;

	// postlinking receiving uniform location //
	modelMatrixUniform_pPixels      	= glGetUniformLocation(pPixels, "modelMatrix");
	viewMatrixUniform_pPixels       	= glGetUniformLocation(pPixels, "viewMatrix");
	projectionMatrixUniform_pPixels 	= glGetUniformLocation(pPixels, "projectionMatrix");

    // debug
    //fprintf(gpFile, "Exitting createPixelShaderProgram()\n");

    return 0;
}


void createPixelBuffers(void)
{
	// code

	// for n loaded objects
	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		// if there is a texture atlas
		if (models[i].pAtlasTexture)
		{
			GLfloat* positionBuffer = new GLfloat[models[i].pAtlasWidth * models[i].pAtlasHeight * 3];

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, models[i].pAtlasTexture);
			glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_FLOAT, positionBuffer);

			const GLuint atlasPixelSize = models[i].pAtlasWidth * models[i].pAtlasHeight * 2;

			GLint *pixels = (GLint *)malloc(atlasPixelSize * sizeof(GLint)); //  * 2 as its x and y
			if (!pixels)
			{
				fprintf(gpFile, "Memory Allocation Failed.Returning Now...\n");
				return;
			}

			glPointSize(1.0); // = 1.0: exactly one voxel per vertex
							// > 1.0: more than 1 voxel per inserted point (might close holes with too samll atlas)

			int counter = 0;
			for (int y = 0; y < models[i].pAtlasHeight; y++)
			{
				for (int x = 0; x < models[i].pAtlasWidth; x++)
				{
					float z = positionBuffer[(3 * y * models[i].pAtlasWidth + 3 * x) + 2];
					if (z < 99.9) // valid
					{
						pixels[counter++] = x;
						pixels[counter++] = y;
					}
				}
			}

			glGenVertexArrays(1, &models[i].vao_pixels);
			glBindVertexArray(models[i].vao_pixels);

			glGenBuffers(1, &models[i].vbo_pixels_position);
			glBindBuffer(GL_ARRAY_BUFFER, models[i].vbo_pixels_position);
			glBufferData(GL_ARRAY_BUFFER, atlasPixelSize * sizeof(GLint), pixels, GL_STATIC_DRAW);
			glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 2, GL_INT, GL_FALSE, 0, NULL);
			glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
			glBindBuffer(GL_ARRAY_BUFFER, 0);

			glBindVertexArray(0);

			free(pixels);
			
			delete[] positionBuffer;

			glBindTexture(GL_TEXTURE_2D, 0);

			models[i].pNumPixels = counter/2;

			// debug
			//fprintf(gpFile, "Done. Reduced from  %d\t points to %d\t points.\n", (models[i].pAtlasWidth * models[i].pAtlasHeight), models[i].pNumPixels); // /2 as x and y coordinates for a single vertex
		}
		else
		{
			fprintf(gpFile, "Texture Atlas is Not Present\n");
		}

	}

    // debug
    //fprintf(gpFile, "Exitting createPixels()\n");
}

GLint PreparePixelPipeline(void)
{
	// shader program
	if (createPixelShaderProgram() < 0)
	{
		//debug
		fprintf(gpFile, "Creating Pixel Shader Failed.Exitting Now...\n");
		return -1;
	}

	// buffers
	createPixelBuffers();

	// fbo

	return 0;
}


void deletePixels(void)
{
	// debug
    //fprintf(gpFile, "Entering deletePixels()\n");

	// delete atlas texture - done in deleteAtlas method

	for (int i = 0; i < MAX_OBJECTS; i++)
	{
		if (models[i].vao_pixels)
		{
			glDeleteVertexArrays(1, &models[i].vao_pixels);
			models[i].vao_pixels = 0;
		}

		if (models[i].vbo_pixels_position)
		{
			glDeleteBuffers(1, &models[i].vbo_pixels_position);
			models[i].vbo_pixels_position = 0;
		}
	}

	// safe Release //
	if (pPixels)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pPixels);

		// ask pPixels how many shaders are attached to you
		glGetProgramiv(pPixels, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pPixels, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pPixels, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pPixels);
		pPixels = 0;
		glUseProgram(0);
	} // end if block of pPixels//

	// debug
    //fprintf(gpFile, "Exitting deleteAtlas()\n");
}

#endif