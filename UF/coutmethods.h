/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef COUTMETHODS_H
#define COUTMETHODS_H

void coutMatrixFloat(const GLfloat* matrix) 
{
	for (int y= 0; y<4; y++)
	{
		for(int x = 0; x<4; x++)
			 fprintf(gpFile,"%f\t\t", matrix[x*4+y]);
		 fprintf(gpFile,"\n");
	}
}

void coutMatrix(const vmath::mat4 matrix)
{
   fprintf(gpFile,"\n");
   fprintf(gpFile,"%f\t\t%f\t\t%f\t\t%f\n", matrix[0][0], matrix[1][0], matrix[2][0], matrix[3][0]);
   fprintf(gpFile,"%f\t\t%f\t\t%f\t\t%f\n", matrix[0][1], matrix[1][1], matrix[2][1], matrix[3][1]);
   fprintf(gpFile,"%f\t\t%f\t\t%f\t\t%f\n", matrix[0][2], matrix[1][2], matrix[2][2], matrix[3][2]);
   fprintf(gpFile,"%f\t\t%f\t\t%f\t\t%f\n", matrix[0][3], matrix[1][3], matrix[2][3], matrix[3][3]);
   fprintf(gpFile,"\n");
}

void coutMatrixglm(const glm::mat4 matrix)
{
   fprintf(gpFile,"\n");
   fprintf(gpFile,"%f\t%f\t%f\t%f\n", matrix[0].x, matrix[1].x, matrix[2].x, matrix[3].x);
   fprintf(gpFile,"%f\t%f\t%f\t%f\n", matrix[0].y, matrix[1].y, matrix[2].y, matrix[3].y);
   fprintf(gpFile,"%f\t%f\t%f\t%f\n", matrix[0].z, matrix[1].z, matrix[2].z, matrix[3].z);
   fprintf(gpFile,"%f\t%f\t%f\t%f\n", matrix[0].w, matrix[1].w, matrix[2].w, matrix[3].w);
   fprintf(gpFile,"\n");
}

#endif COUTMETHODS_H