/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef SAMPLER_H
#define SAMPLER_H

GLuint trilinearSampler;
GLuint pointSampler;

void PrepareSamplers(void)
{
    // code

    // POINT - SAMPLER

    glGenSamplers(1, &pointSampler);

    glSamplerParameteri(pointSampler, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glSamplerParameteri(pointSampler, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glSamplerParameteri(pointSampler, GL_TEXTURE_COMPARE_MODE, GL_NONE);

    glSamplerParameteri(pointSampler, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glSamplerParameteri(pointSampler, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glSamplerParameteri(pointSampler, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glSamplerParameterfv(pointSampler, GL_TEXTURE_BORDER_COLOR, &glm::vec4(1.0)[0]); // initialized with default values
    glSamplerParameterf(pointSampler, GL_TEXTURE_MIN_LOD, -FLT_MAX);
    glSamplerParameterf(pointSampler, GL_TEXTURE_MAX_LOD, FLT_MAX);
    glSamplerParameterf(pointSampler, GL_TEXTURE_LOD_BIAS, 0.0f);
    glSamplerParameteri(pointSampler, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);

    // TRILINEAR - SAMPLER

	glGenSamplers(1, &trilinearSampler);

    glSamplerParameteri(trilinearSampler, GL_TEXTURE_MIN_FILTER ,GL_LINEAR_MIPMAP_LINEAR); 
    glSamplerParameteri(trilinearSampler, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glSamplerParameteri(trilinearSampler, GL_TEXTURE_COMPARE_MODE, GL_NONE);

	glSamplerParameteri(trilinearSampler, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glSamplerParameteri(trilinearSampler, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glSamplerParameteri(trilinearSampler, GL_TEXTURE_WRAP_R, GL_REPEAT);
	glSamplerParameterfv(trilinearSampler, GL_TEXTURE_BORDER_COLOR, &glm::vec4(1.0)[0]); // initialized with default values
	glSamplerParameterf(trilinearSampler, GL_TEXTURE_MIN_LOD, -FLT_MAX);
	glSamplerParameterf(trilinearSampler, GL_TEXTURE_MAX_LOD,  FLT_MAX);
	glSamplerParameterf(trilinearSampler, GL_TEXTURE_LOD_BIAS, 0.0f);
	glSamplerParameteri(trilinearSampler, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
}

void DeleteSamplers(void)
{
    // code
    
	if (trilinearSampler)
	{
		glDeleteSamplers(1, &trilinearSampler);
		trilinearSampler = 0;
	}

	if (pointSampler)
    {
        glDeleteSamplers(1, &pointSampler);
        pointSampler = 0;
    }
}

#endif
