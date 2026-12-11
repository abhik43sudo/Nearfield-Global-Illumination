/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */

#ifndef ATLASRENDERER_H
#define ATLASRENDERER_H

#define ATLAS_WIDTH  1024
#define ATLAS_HEIGHT 1024

GLuint mFBOAtlas;

GLuint pAtlasPosition;

GLuint modelMatrixUniform_pAtlas;
GLuint viewMatrixUniform_pAtlas;


GLint createAtlasShaderProgram(GLvoid)
{

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	// *** VERTEX SHADER ***
	GLuint vs = LoadShaders("./media/shaders/AtlasPosition.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	// *** FRAGMENT SHADER ***
	GLuint fs = LoadShaders("./media/shaders/AtlasPosition.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}

	// *** SHADER PROGRAM ***
	// create 
	pAtlasPosition = glCreateProgram();

	glAttachShader(pAtlasPosition, vs);
	glAttachShader(pAtlasPosition, fs);

	// prelinking binding to vertex attribute //
	glBindAttribLocation(pAtlasPosition, AMC_ATTRIBUTE_POSITION, 			"vPosition");
	glBindAttribLocation(pAtlasPosition, AMC_ATTRIBUTE_ATLAS_TEXCOORD, 		"vAtlasTexcoord");
	
	// Link the shader pAtlasPosition
	glLinkProgram(pAtlasPosition);
	glGetProgramiv(pAtlasPosition, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pAtlasPosition, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pAtlasPosition, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Atlas Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pAtlasPosition, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pAtlasPosition, fs);
	glDeleteShader(fs);
	fs = 0;

	// postlinking receiving uniform location //
	modelMatrixUniform_pAtlas      	= glGetUniformLocation(pAtlasPosition, "modelMatrix");
	viewMatrixUniform_pAtlas       	= glGetUniformLocation(pAtlasPosition, "viewMatrix");

	return 0;
}

GLvoid createAtlasFBO(GLvoid)
{
	// initialize with empty textures
	for (GLint i = 0; i < MAX_OBJECTS; i++)
	{
		// initialize height and width
		models[i].pAtlasWidth 	= ATLAS_WIDTH;
		models[i].pAtlasHeight  = ATLAS_HEIGHT;

		// create Empty Textures
		models[i].pAtlasTexture = createEmpty2DTexture(models[i].pAtlasWidth, models[i].pAtlasHeight, GL_RGBA16F, GL_RGBA, GL_FLOAT);
	}

	// create FBO
	glGenFramebuffers(1, &mFBOAtlas);
	glBindFramebuffer(GL_FRAMEBUFFER, mFBOAtlas);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, models[0].pAtlasTexture, 0);
	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	
	// debug
	// error checking
	//fprintf(gpFile, "[FBO Status] Atlas: %s\n", checkFramebufferStatus().c_str());
    
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLint PrepareAtlasPipeline(GLvoid)
{
    // code

	// shader program
	if (createAtlasShaderProgram() < 0)
	{
		fprintf(gpFile, "Creating Atlas Shader Program Failed. Exitting Now...\n");
		return -1;
	}

	// buffers
	
	// fbo
	createAtlasFBO();
	
	return 0;
}

GLvoid renderTextureAtlas(GLint index)
{
    // code
	// debug
    //// fprintf(gpFile, "Entering renderTextureAtlas()\n");

    glViewport(0, 0, models[index].pAtlasWidth, models[index].pAtlasHeight);
    glClearColor(0, 0, 100, 0);

    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, models[index].pAtlasTexture, 0);
    glClear(GL_COLOR_BUFFER_BIT);

	mat4 modelMatrix = mat4::identity();
	mat4 viewMatrix  = mat4::identity();	

	// debug
	//fprintf(gpFile, "Render Texture Atlas - Model View Matrix\n");
	//coutMatrix(modelMatrix * viewMatrix);

	glUniformMatrix4fv(modelMatrixUniform_pAtlas, 		 1, GL_FALSE, modelMatrix);
	glUniformMatrix4fv(viewMatrixUniform_pAtlas,  		 1, GL_FALSE, viewMatrix);

    
	// render scene

	glBindVertexArray(models[index].vao_model);
	
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, models[index].vbo_model_element);

	// for each group
    for(unsigned int g = 0; g < models[index].pGroups.size(); g++)
    {
        Group currentGroup = models[index].pGroups.at(g);

        // for each sub group
        for (unsigned int i = 0; i < currentGroup.subGroup.size(); i++)
		{
			// draw
			glDrawElements(GL_TRIANGLES, currentGroup.subGroup.at(i).triangles.size() * 3, GL_UNSIGNED_INT, (void *)((currentGroup.subGroup.at(i).stride) * 3 * sizeof(GLuint)));
		}
    }

	glBindVertexArray(0);

	// debug
    //// fprintf(gpFile, "Exitting renderTextureAtlas()\n");
}


GLvoid prepareAtlas(GLvoid)
{
	// debug
    // fprintf(gpFile, "Entering prepareAtlas()\n");

    glBindFramebuffer(GL_FRAMEBUFFER, mFBOAtlas);
    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    glUseProgram(pAtlasPosition);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    // for n loaded objects
	for (GLint i = 0; i < MAX_OBJECTS; i++)
    renderTextureAtlas(i);
	

    glUseProgram(0);
	
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	// debug
    // fprintf(gpFile, "Exitting prepareAtlas()\n");
}

GLuint getAtlasTexture(GLint index)
{
	Model model = getModel(index);
	
	return model.pAtlasTexture;
}

GLvoid deleteAtlas(GLvoid)
{
	// debug
    // fprintf(gpFile, "Entering deleteAtlas()\n");

	for (GLint i = 0; i < MAX_OBJECTS; i++)
	{
		if (models[i].pAtlasTexture)
		{
			glDeleteTextures(1, &models[i].pAtlasTexture);
			models[i].pAtlasTexture = 0;
		}
	}

	if (mFBOAtlas)
	{
		glDeleteFramebuffers(1, &mFBOAtlas);
		mFBOAtlas = 0;
	}

	// safe Release //
	if (pAtlasPosition)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pAtlasPosition);

		// ask pAtlasPosition how many shaders are attached to you
		glGetProgramiv(pAtlasPosition, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pAtlasPosition, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pAtlasPosition, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pAtlasPosition);
		pAtlasPosition = 0;
		glUseProgram(0);
	} // end if block of pAtlasPosition//

	// debug
    // fprintf(gpFile, "Exitting deleteAtlas()\n");
}

#endif
