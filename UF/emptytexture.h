/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */

#ifndef EMPTYTEXTURE_H
#define EMPTYTEXTURE_H

GLuint createEmpty2DTexture(int width, int height,
				GLint internalFormat, GLenum pixelFormat, GLenum pixelType,
				GLint minFilter = GL_NEAREST, GLint magFilter = GL_NEAREST, GLvoid* data = 0)
{
	GLuint tex;

	glGenTextures(1, &tex);
	
   glBindTexture(GL_TEXTURE_2D, tex);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, pixelFormat, pixelType, data);

	return tex;
}

GLuint createEmpty2DTextureV2(int width, int height,
				GLint internalFormat,
				GLint minFilter = GL_NEAREST, GLint magFilter = GL_NEAREST)
{
   GLuint tex;

   glGenTextures(1, &tex);

   glBindTexture(GL_TEXTURE_2D, tex);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
   glTexStorage2D(GL_TEXTURE_2D, 1, internalFormat, width, height);

   return tex;
}

GLuint createEmpty2DTextureV3(int width, int height,
				GLint internalFormat)
{
   GLuint tex;

   glGenTextures(1, &tex);
   glBindTexture(GL_TEXTURE_2D, tex);
   glTexStorage2D(GL_TEXTURE_2D, 1, internalFormat, width, height);

   return tex;
}

GLuint createEmpty2DArrayTexture(GLsizei width, GLsizei height, GLsizei depth, GLenum internalFormat, 
            GLsizei level)
{
   GLuint tex;

   glGenTextures(1, &tex);
   glBindTexture(GL_TEXTURE_2D_ARRAY, tex);
   glTexStorage3D(GL_TEXTURE_2D_ARRAY, level, internalFormat, width, height, depth); /// depth is used as index/slice into texture array


   /*for(int i = 0; i < depth; i++)
   {
      glTextureSubImage3D(tex,
                        0,
                        0,
                        0,
                        i,
                        width, height,
                        1,
                        GL_RGBA,
                        GL_UNSIGNED_BYTE,
                        NULL);
   }*/

   // using default texture parameters

   return tex;
}

GLvoid setClampToBorder(GLenum target, float borderColorR, float borderColorG, float borderColorB, float borderColorA)
{
   GLfloat color[4] = {borderColorR, borderColorG, borderColorB, borderColorA};
   glTexParameterfv(target, GL_TEXTURE_BORDER_COLOR, color);
   glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
   glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
}

GLvoid setComparisonModesShadow(GLenum target)
{
   // set comparison modes (also needed for shaders)
   // compare texture value with r-component of tex-coord
   glTexParameteri(target, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_R_TO_TEXTURE); 
   // set comparison: (r/q <= texture (s/q, t/q ) ) ? 1: 0
   glTexParameteri(target, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
   GLfloat white[4] = {1, 1, 1, 1};
   GLfloat black[4] = {0, 0, 0, 1};
   setClampToBorder(target, 0, 0, 0, 1); // black
}


GLuint createEmptyCubeShadowMap3DTexture(int width, int height, int depth,
				GLint internalFormat,
				GLint minFilter = GL_NEAREST, GLint magFilter = GL_NEAREST)
{
	GLuint tex;

	glGenTextures(1, &tex);
	
   glBindTexture(GL_TEXTURE_CUBE_MAP_ARRAY, tex);
   glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_MIN_FILTER, minFilter);
	glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_MAG_FILTER, magFilter);
   glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
   glTexParameteri(GL_TEXTURE_CUBE_MAP_ARRAY, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
	glTexStorage3D(GL_TEXTURE_CUBE_MAP_ARRAY, 1, internalFormat, width, height, depth*6);

	return tex;
}

void setClampToBorder3D(GLenum target, float borderColorR, float borderColorG, float borderColorB, float borderColorA)
{
   GLfloat color[4] = {borderColorR, borderColorG, borderColorB, borderColorA};
   glTexParameterfv(target, GL_TEXTURE_BORDER_COLOR, color);
   glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
   glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
   glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);
}

void setComparisonModesCubeMapShadow(GLenum target)
{

   // compare texture value with r-component of tex-coord
   glTexParameteri(target, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_R_TO_TEXTURE); 

   glTexParameteri(target, GL_TEXTURE_COMPARE_FUNC, GL_LEQUAL);
   GLfloat white[4] = {1, 1, 1, 1};
   GLfloat black[4] = {0, 0, 0, 1};
   setClampToBorder3D(target, 0, 0, 0, 1); // black
}

#endif
