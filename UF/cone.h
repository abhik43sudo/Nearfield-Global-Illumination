/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef CONE_H
#define CONE_H

/*
* Ref - freeglut 3.0 source code
*/


GLfloat  *con_vertices = NULL;
GLfloat  *cone_normals  = NULL;
GLushort *cone_elements = NULL;

GLuint vao_cone;
GLuint vbo_cone_position;
GLuint vbo_cone_texture;
GLuint vbo_cone_normal;
GLuint vbo_cone_element;

unsigned int coneElementsCount;
unsigned int coneVerticesCount;

void drawCone(void)
{
	// code
	glBindVertexArray(vao_cone);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_cone_element);
	glDrawElements(GL_TRIANGLE_STRIP, coneElementsCount, GL_UNSIGNED_SHORT, 0);
	glBindVertexArray(0);
}

void makeCone(float fRadius, int iSlices, int iStacks, int iHeight)
{
    void allocateConeMeshMemory(int, int, int, int);
	void circleTable(GLfloat**, GLfloat**, const int, const GLboolean);
	void conePrepareToDraw(void);

    // code
    coneVerticesCount = iSlices * (iStacks + 2) + 1;	/* need two extra stacks for closing off top and bottom with correct cone_normals */
    coneElementsCount = (iStacks+1) * ((iSlices+1) * 2);

    allocateConeMeshMemory(coneVerticesCount, coneElementsCount, iSlices, iStacks);

    // generate cone attributs
    int i, j;
	int idx = 0; /* idx into vertex/normal buffer */

	/* Pre-computed circle */
	float *sint, *cost;

	/* step in z and radius as iStacks are drawn */
	float z = 0;
	float r = (GLfloat)fRadius;
	
	const float zStep = (float)iHeight  / ((iStacks > 0)  ? iStacks : 1);
	const float rStep = (float)fRadius  / (( iStacks > 0) ? iStacks : 1);

	/*scaling factors for vertex cone_normals */
	const float cosn = (float) (iHeight / sqrt(iHeight * iHeight + fRadius * fRadius));
	const float sinn = (float) (fRadius / sqrt(iHeight * iHeight + fRadius * fRadius));

	/* number of unique con_vertices */
	if (iSlices == 0 || iStacks < 1)
	{
		/* nothing to generate */
		coneVerticesCount = 0;
		return;
	}

	if (coneVerticesCount > 65535)
	{
		//fprintf(gpFile, "Too many iSlices or iStacks requested.\n");
		return;
	}

	/* pre-computed circle */
	circleTable(&sint, &cost, -iSlices, GL_FALSE);

	//z = 0;
	/* top on Z-axis */
	con_vertices[0] =  0.f;
	con_vertices[1] =  0.f;
	con_vertices[2] =  z;
	cone_normals [0] =  0.f;
	cone_normals [1] =  0.f;
	cone_normals [2] = -1.f;
	idx = 3;
	/* other on top (get cone_normals righ) */
	for (j = 0; j < iSlices; j++, idx += 3)
	{
		con_vertices[idx    ] = cost[j] * r;
		con_vertices[idx + 1] = sint[j] * r;
		con_vertices[idx + 2] = z;
		cone_normals [idx	   ] = 0.f;
		cone_normals [idx + 1] = 0.f;
		cone_normals [idx + 2] = -1.f;
	}

	/* each stack */
	for (i = 0; i < iStacks+1; i++)
	{
		for (j = 0; j < iSlices; j++, idx += 3)
		{
			con_vertices[idx	   ] = cost[j] * r;
			con_vertices[idx + 1] = sint[j] * r;
			con_vertices[idx + 2] = z;
			cone_normals [idx	   ] = cost[j] * cosn;
			cone_normals [idx + 1] = sint[j] * cosn;
			cone_normals [idx + 2] = sinn;
		}

		z += zStep;
		r -= rStep;
	}
	
	/* Release sin and cos tables */
	free(sint);
	free(cost);

    // generate cone_elements
    GLushort offset;
	i = 0;
    j = 0;
    idx = 0;

	if (!(*cone_elements))
	{
		free(cone_elements);
		//fprintf(gpFile, "Falied to allocate memory in generateCone().\n");
	}

	/* top stack */
	for (j = 0, idx = 0; j < iSlices; j++, idx += 2)
	{
		cone_elements[idx	] = 0;
		cone_elements[idx + 1] = j + 1;
	}
	cone_elements[idx	] = 0;
	cone_elements[idx + 1] = 1;
	idx += 2;

	/* middle stack */
	/* strip indices are relative to first index belonging to stip, NOT relative to first vertex/normal pair in array */
	for (i = 0; i < iStacks; i++, idx += 2)
	{
		offset = 1 + (i + 1) * iSlices;	/* triangle_strip indices start at 1 (0 is top vertex), and we advance one stack down as we go along */
		for (j = 0; j < iSlices; j++, idx += 2)
		{
			cone_elements[idx	] = offset + j;
			cone_elements[idx + 1] = offset + j + iSlices;
		}
		cone_elements[idx	] = offset;
		cone_elements[idx + 1] = offset + iSlices;
	}

    conePrepareToDraw();
}


void conePrepareToDraw(void)
{
    void cleanupConeMeshData(void);

    // code
	glGenVertexArrays(1, &vao_cone); //create VAO
	glBindVertexArray(vao_cone); // Bind with VAO
	// position
	glGenBuffers(1, &vbo_cone_position); // GPU give me space
	glBindBuffer(GL_ARRAY_BUFFER, vbo_cone_position); 
	glBufferData(GL_ARRAY_BUFFER, coneVerticesCount * 3 * sizeof(con_vertices[0]), con_vertices, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// cone_normals
	glGenBuffers(1, &vbo_cone_normal);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_cone_normal);
	glBufferData(GL_ARRAY_BUFFER, coneVerticesCount * 3 * sizeof(cone_normals[0]), cone_normals, GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMALS, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMALS);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// cone_elements
	glGenBuffers(1, &vbo_cone_element);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_cone_element);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,  coneElementsCount * sizeof(cone_elements[0]), cone_elements, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	glBindVertexArray(0); //Unbind with VAO

     // after sending data to GPU, now we can free our arrays
    cleanupConeMeshData();
}

void allocateConeMeshMemory(int vertexCount, int indicesCount, int iSlices, int iStacks)
{
    void cleanupConeMeshData(void);

    // code
    cleanupConeMeshData();

    /* Allocate vertex and cone_normals buffers, bail out if memory allocation fails */
	con_vertices 	= (GLfloat *)malloc(coneVerticesCount * 3 * sizeof(GLfloat));
	cone_normals  	= (GLfloat *)malloc(coneVerticesCount * 3 * sizeof(GLfloat));
	cone_elements 	= (GLushort *)malloc((iSlices+1) * 2 * (iStacks+1) * sizeof(GLushort));

    if (!(*con_vertices) || !(*cone_normals) || !(*cone_elements))
	{
		free(con_vertices);
		free(cone_normals);
        free(cone_elements);
        return;
		//fprintf(gpFile, "Failed to allocate memory in generateCone().\n");
	}
}

void circleTable(GLfloat **sint, GLfloat **cost, const int n, const GLboolean halfCircle)
{	
	int i;

	/* Table size, the sign of n flips the circle direction */
	const int size = abs(n);

	/* Determine the angle between samples */
	const GLfloat angle = (halfCircle ? 1 : 2) * (GLfloat)M_PI / (GLfloat) ( (n == 0) ? 1 : n );
	
	/* Allocate memory for n samples, plus duplicate of first entry at the end */
	*sint = (GLfloat *)malloc(sizeof(GLfloat) * (size+1));
	*cost = (GLfloat *)malloc(sizeof(GLfloat) * (size+1));

	/* Bail out if memory allocation fails. */
	if (!(*sint) || !(*cost))
	{
		free(*sint);
		free(*cost);
		return;
	}

	/* Compute cos and sin around the circle */
	(*sint)[0] = 0.0;
	(*cost)[0] = 1.0;

	for (i = 1; i < size; i++)
	{
		(*sint)[i] = (GLfloat)sin(angle * i);
		(*cost)[i] = (GLfloat)cos(angle * i);
	}

	if (halfCircle)
	{
		(*sint)[size] = 0.0f;	/* sin PI */
		(*cost)[size] = -1.0f;	/* cos PI */
	}
	else
	{
		/* Last sample is duplicate of the first (sin or cos of 2 PI) */
		(*sint)[size] = (*sint)[0];
		(*cost)[size] = (*cost)[0];
	}
}

void cleanupConeMeshData(void)
{
    if (cone_elements != NULL)
    {
        free(cone_elements);
        cone_elements = NULL;
    }

    if (con_vertices != NULL)
    {
        free(con_vertices);
        con_vertices = NULL;
    }

    if (cone_normals != NULL)
    {
        free(cone_normals);
        cone_normals = NULL;
    }
}

void deleteCone(void)
{
	if (vao_cone)
	{
		glDeleteVertexArrays(1, &vao_cone);
		vao_cone = 0;
	}

	if (vbo_cone_position)
	{
		glDeleteBuffers(1, &vbo_cone_position);
		vbo_cone_position = 0;
	}

	if (vbo_cone_element)
	{
		glDeleteBuffers(1, &vbo_cone_element);
		vbo_cone_element = 0;
	}

	if (vbo_cone_normal)
	{
		glDeleteBuffers(1, &vbo_cone_normal);
		vbo_cone_normal = 0;
	}

	if (vbo_cone_texture)
	{
		glDeleteBuffers(1, &vbo_cone_texture);
		vbo_cone_texture = 0;
	}
}

#endif