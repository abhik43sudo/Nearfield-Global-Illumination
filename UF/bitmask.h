/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef BITMASK_H
#define BITMASK_H

GLuint pVoxelRays;
GLuint bitmaskXORSamplerUniform;

///
/// Creates the bitmask-texture for z-lookup in voxelization fragment shader
/// Need more understanding of this
void create1DBitmaskOR()
{

	int bits = 32; // bits per texture channel
	GLuint bitposition =(GLuint)(pow(2.0,(double)bits-1));//0x80000000U;
	GLuint R,G,B,A;
	int counter = 0;

	std::vector<GLuint> bitmaskORData;
	for(int i = 0; i< 4*bits ; i++)
	{
		if (counter == bits) // reset
		{
			counter = 0;
			bitposition = (GLuint)(pow(2.0,(double)bits-1));
		}

		if (i < bits) // first 31 texels: 1-bit in R
		{
			R = bitposition;
			G = 0;
			B = 0;
			A = 0;
		}
		if (bits <= i && i < 2*bits) // G
		{
			R = 0;
			G = bitposition;
			B = 0;
			A = 0;
		}
		if (2*bits <= i && i < 3*bits) // B
		{
			R = 0;
			G = 0;
			B = bitposition;
			A = 0;
		}
		if (3*bits <= i && i < 4*bits) // A
		{
			R = 0;
			G = 0;
			B = 0;
			A = bitposition;
		}
		bitmaskORData.push_back(R); // R
		bitmaskORData.push_back(G); // G
		bitmaskORData.push_back(B); // B
		bitmaskORData.push_back(A); // A

		counter++;
		bitposition = bitposition >> 1;

	}

	// assign lookup-data to new 1D texture
    GLuint bitmaskOR;
	glGenTextures(1, &bitmaskOR);
	glBindTexture(GL_TEXTURE_1D, bitmaskOR);
	glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
	glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexImage1D(GL_TEXTURE_1D, 0, GL_RGBA32UI, 4*bits, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, &bitmaskORData[0]);

    texturePoolAdd("bitmaskOR", bitmaskOR);
}


///
/// Creates the bitmask-texture used for creation 
/// of the voxel ray bitmasks.
///
GLvoid create1DBitmaskXOR(GLvoid)
{
	int bits = 32; // bits per texture channel
	GLuint all_1 =(GLuint)(pow(2.0,(double)bits)-1);//)0x7FFFFFFFU; // (2^31 -1)
	GLuint shifted_ones = all_1;
	GLuint R,G,B,A;
	int counter = 0;
	std::vector<GLuint> bitmaskData;
	for(int i = 0; i < 4*bits; i++)
	{
		if (counter == bits) //reset
		{
			counter = 0;
			shifted_ones = all_1;
		}
		
		if (i < bits) // first 31 texels: 1-bit in R
		{
			R = shifted_ones;
			G = all_1;
			B = all_1;
			A = all_1;
		}
		if (bits <= i && i < 2*bits) // G
		{
			R = 0;
			G = shifted_ones;
			B = all_1;
			A = all_1;
		}
		if (2*bits <= i && i < 3*bits) // B
		{
			R = 0;
			G = 0;
			B = shifted_ones;
			A = all_1;
		}
		if (3*bits <= i && i < 4*bits) // A
		{
			R = 0;
			G = 0;
			B = 0;
			A = shifted_ones;
		}
		bitmaskData.push_back(R); // R
		bitmaskData.push_back(G); // G
		bitmaskData.push_back(B); // B
		bitmaskData.push_back(A); // A

		counter++;
		shifted_ones = shifted_ones >> 1;

	}

	// assign lookup-data to new empty tex
   	GLuint bitmaskXOR;
	glGenTextures(1, &bitmaskXOR);
	glBindTexture(GL_TEXTURE_1D, bitmaskXOR);
	glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
	glTexParameteri(GL_TEXTURE_1D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
	glTexParameteri(GL_TEXTURE_1D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexImage1D(GL_TEXTURE_1D, 0, GL_RGBA32UI, 4*bits, 0, GL_RGBA_INTEGER, GL_UNSIGNED_INT, &bitmaskData[0]);

   	texturePoolAdd("bitmaskXOR", bitmaskXOR);
}

GLint createVoxelRaysShaderProgram(GLvoid)
{
    // code

	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength = 0;
	GLchar *szInfoLog = NULL;

	GLuint vs = LoadShaders("./media/shaders/CreateVoxelRays.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
        return -1;
	}

	GLuint fs = LoadShaders("./media/shaders/CreateVoxelRays.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
        return -1;
	}


	pVoxelRays = glCreateProgram();

	glAttachShader(pVoxelRays, vs);
	glAttachShader(pVoxelRays, fs);


	glBindAttribLocation(pVoxelRays, AMC_ATTRIBUTE_POSITION, 		"vPosition");
	glBindAttribLocation(pVoxelRays, AMC_ATTRIBUTE_TEXCOORD0, 		"vTexcoord");

	glLinkProgram(pVoxelRays);
	glGetProgramiv(pVoxelRays, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(pVoxelRays, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(pVoxelRays, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Create Voxel Rays Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
                return -1;
			}
		}
	}

	glDetachShader(pVoxelRays, vs);
	glDeleteShader(vs);
	vs = 0;
	glDetachShader(pVoxelRays, fs);
	glDeleteShader(fs);
	fs = 0;

    bitmaskXORSamplerUniform = glGetUniformLocation(pVoxelRays, "bitmaskXOR");

    return 0;
}


/// Ray Bitmasks for hierarchical voxel mipmap intersection test
GLvoid create2DBitmaskXORRays()
{
	if(texturePoolGet("bitmaskXORRays") != 0)
		return;

	// create 1DBitmaskXOR first
	create1DBitmaskXOR();

	if (createVoxelRaysShaderProgram() < 0)
	{
		fprintf(gpFile, "Create Voxel Rays Shader Program Failed. Exitting Now...\n");
		return;   
	}
	
	GLuint bitmaskXORRays 	 = createEmpty2DTexture(128, 128, GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT);

	GLuint fboTemp;

	glGenFramebuffers(1, &fboTemp);
	glBindFramebuffer(GL_FRAMEBUFFER, fboTemp);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, bitmaskXORRays, 0);                                                                           
	glDrawBuffer(GL_COLOR_ATTACHMENT0);

	glViewport(0, 0, 128, 128);

	glUseProgram(pVoxelRays);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_1D, texturePoolGet("bitmaskXOR"));
	glUniform1i(bitmaskXORSamplerUniform, 0);

	glDepthMask(GL_FALSE); // do not write this quad to the depth buffer

	glBindVertexArray(vao_quad);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
	
	glDepthMask(GL_TRUE);

	glUseProgram(0);
	
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);                                                                           
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	glDeleteFramebuffers(1, &fboTemp);

	texturePoolAdd("bitmaskXORRays", bitmaskXORRays);
}

#endif