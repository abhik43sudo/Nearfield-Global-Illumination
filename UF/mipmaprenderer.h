/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */

#ifndef MIPMAP_H
#define MIPMAP_H

GLuint pMipmap;

GLuint modelMatrixUniform_pMipmap;
GLuint viewMatrixUniform_pMipmap;
GLuint projectionMatrixUniform_pMipmap;

GLuint voxelTextureUnifrom_pMipmap;
GLuint levelUniform_pMipmap;
GLuint inverseTexSizeUniform_pMipmap;

GLuint fboMipmap;

GLint createMipmapShaderProgram(GLvoid)
{
    // code

	GLint iProgramLinkStatus    = 0;
	GLint iInfoLogLength        = 0;
	GLchar *szInfoLog           = NULL;

	GLuint vs = LoadShaders("./media/shaders/MipmapVoxelTexture.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/MipmapVoxelTexture.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}


	pMipmap = glCreateProgram();

	glAttachShader(pMipmap, vs);
	glAttachShader(pMipmap, fs);

	glBindAttribLocation(pMipmap, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pMipmap, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");
	
	glLinkProgram(pMipmap);
	glGetProgramiv(pMipmap, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pMipmap, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pMipmap, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pMipmap, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pMipmap, fs);
	glDeleteShader(fs);
	fs = 0;

	modelMatrixUniform_pMipmap      	= glGetUniformLocation(pMipmap, "modelMatrix");
	viewMatrixUniform_pMipmap       	= glGetUniformLocation(pMipmap, "viewMatrix");
    projectionMatrixUniform_pMipmap     = glGetUniformLocation(pMipmap, "projectionMatrix");

    voxelTextureUnifrom_pMipmap         = glGetUniformLocation(pMipmap, "voxelTexture");
    levelUniform_pMipmap                = glGetUniformLocation(pMipmap, "level");
    inverseTexSizeUniform_pMipmap       = glGetUniformLocation(pMipmap, "inverseTexSize");


    return 0;
}

GLuint computeMaxLevel(GLuint resolution)
{
    GLuint count = 0;
    while (resolution%2 == 0)
    {
        resolution /= 2;
        count++;
    }

    return count;
}

GLvoid createMipmapFBO(GLvoid)
{
    glGenFramebuffers(1, &fboMipmap);
    glBindFramebuffer(GL_FRAMEBUFFER, fboMipmap);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, getVoxelTexture(), 0); // default color attachment
    glDrawBuffer(GL_COLOR_ATTACHMENT0);

    // debug
    //fprintf(gpFile, "  <>   [FBO Status] MIPMAP %s\n", checkFramebufferStatus().c_str());

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // attach mipmaps to binary voxel texture

    GLuint voxelTexture = getVoxelTexture();
    GLuint resolution   = getVoxelTextureRes();

    GLuint maxLevel = computeMaxLevel(resolution);

    glBindTexture(GL_TEXTURE_2D, voxelTexture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    GLint div = 2;
    for (GLuint level = 1; level <= maxLevel; level++)
    {
        glTexImage2D(GL_TEXTURE_2D, level, GL_RGBA32UI, resolution/div, resolution/div, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, 0); ///< GL_RGBA32UI used as its voxel texture to which we are attaching
        div = div << 1;
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}

GLint PrepareMipmapPipeline(GLvoid)
{
    // code

    // shader program
    if (createMipmapShaderProgram() < 0)
    {
        fprintf(gpFile, "Creating Mipmap Shader program Failed.Exitting Now...\n");
        return -1;
    }

    // buffers

    // fbo
    createMipmapFBO();

    return 0;
}

GLvoid prepareMipmaps(GLvoid)
{
    GLuint resolution = getVoxelTextureRes();

    GLuint maxLevel = computeMaxLevel(resolution);

    // debug
    //fprintf(gpFile, "Mipmap Max Level %d\n", maxLevel);

    glUseProgram(pMipmap);

    glBindFramebuffer(GL_FRAMEBUFFER, fboMipmap);

    // read from
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, getVoxelTexture());
    glUniform1i(voxelTextureUnifrom_pMipmap, 0);

    glUniformMatrix4fv(modelMatrixUniform_pMipmap,      1, GL_FALSE, &glm::mat4(1.0)[0][0]);
    glUniformMatrix4fv(viewMatrixUniform_pMipmap,       1, GL_FALSE, &glm::mat4(1.0)[0][0]);
    glUniformMatrix4fv(projectionMatrixUniform_pMipmap, 1, GL_FALSE, &glm::mat4(1.0)[0][0]);

    for (GLuint i = 0; i < maxLevel; i++)
    {
        // read from
        glUniform1i(levelUniform_pMipmap, i);

        // write to
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, getVoxelTexture(), i+1); /// < check out the last parameter
        
        float invResFloat = static_cast<float>(1.0/(resolution/pow(2.0, double(i))) );
        glUniform1f(inverseTexSizeUniform_pMipmap, invResFloat);
        glViewport(0, 0, static_cast<GLsizei>(resolution/pow(2.0, double(i+1))), static_cast<GLsizei>(resolution/pow(2.0, double(i+1))));

        glBindVertexArray(vao_quad);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    glUseProgram(0);
}

GLvoid deleteMipmaps(GLvoid)
{

    if (fboMipmap)
    {
        glDeleteFramebuffers(1, &fboMipmap);
        fboMipmap = 0;
    }

	// safe Release //
	if (pMipmap)
	{
		GLsizei ShaderCount;
		GLsizei ShaderNumber;

		glUseProgram(pMipmap);

		// ask pMipmap how many shaders are attached to you
		glGetProgramiv(pMipmap, GL_ATTACHED_SHADERS, &ShaderCount);
		GLuint *pShader = (GLuint *)malloc(sizeof(GLuint) * ShaderCount);
		if (pShader)
		{
			// give me attached shaders
			glGetAttachedShaders(pMipmap, ShaderCount, &ShaderCount, pShader);
			for (ShaderNumber = 0; ShaderNumber <= ShaderCount; ShaderNumber++)
			{
				// DetachShader //
				glDetachShader(pMipmap, pShader[ShaderNumber]);
				glDeleteShader(pShader[ShaderNumber]);
				pShader[ShaderNumber] = 0;
			}// end for loop

			free(pShader);
		} // end of if block of pShader

		glDeleteProgram(pMipmap);
		pMipmap = 0;
		glUseProgram(0);
	} // end if block of pMipmap//
}

#endif