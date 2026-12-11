/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef SPHERE_H
#define SPHERE_H


#define VDG_PI 3.14159265358979323846f

// sphere
int   *elements = NULL;
float *verts = NULL;
float *norms = NULL;
float *texCoords = NULL;

int maxElements;
int numElements;
int numVertices;

GLuint vao_sphere[MAX_SPOT_LIGHTS];
GLuint vbo_sphere_position[MAX_SPOT_LIGHTS];
GLuint vbo_sphere_normal[MAX_SPOT_LIGHTS];
GLuint vbo_sphere_element[MAX_SPOT_LIGHTS];
GLuint vbo_sphere_texture[MAX_SPOT_LIGHTS];

void DrawSphere(int index)
{
	glBindVertexArray(vao_sphere[index]);
				
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_sphere_element[index]);
	glDrawElements(GL_TRIANGLES, numElements, GL_UNSIGNED_INT, 0);

	glBindVertexArray(0);
}

void makeSphere(float fRadius, int iSlices, int iStacks)
{
    void modelMeshPrepareToDraw(int);
	void cleanupSphereMeshData(void);
    void sphereMeshAllocate(int);
    void sphereMeshAddTriangle(float[][3], float[][3], float[][2]);

	// added suffix 'f' as to avoid waring of possible precision loss form double to float
	// by adding suffix compiler treat it as float data type
	float drho = VDG_PI / (float)iStacks;
	float dtheta = 2.0f * VDG_PI / (float)iSlices;
	float ds = 1.0f / (float)iSlices;
	float dt = 1.0f / (float)iStacks;
	float t = 1.0f;
	float s = 0.0f;
	int i = 0;
	int j = 0; 

	sphereMeshAllocate(iSlices * iStacks * 6);

	for (i = 0; i < iStacks; i++)
	{
		float rho = i * drho;
		float srho = (float)sin(rho);
		float crho = (float)cos(rho);
		float srhodrho = (float)sin(rho + drho);
		float crhodrho = (float)cos(rho + drho);

		// Many source of OpenGL sphere drawing code uses a triangle fan
		// for the caps of the sphere. This however introduces texturing
		// artifacts at the poles on some OpenGL implementations
		s = 0.0f;

		// initialization of three 2-D arrays, two are 4 x 3 and one is 4 x 2
		float vertex[4][3];
		float normal[4][3];
		float texture[4][2];

		for (j = 0; j < iSlices; j++)
		{
			float theta = (j == iSlices) ? 0.0 : j * dtheta;
			float stheta = (float)-sin(theta);
			float ctheta = (float)cos(theta);

			float x = stheta * srho;
			float y = ctheta * srho;
			float z = crho;

			texture[0][0] = s;
			texture[0][1] = t;
			normal[0][0] = x;
			normal[0][1] = y;
			normal[0][2] = z;
			vertex[0][0] = x * fRadius;
			vertex[0][1] = y * fRadius;
			vertex[0][2] = z * fRadius;

			x = stheta * srhodrho;
			y = ctheta * srhodrho;
			z = crhodrho;

			texture[1][0] = s;
			texture[1][1] = t - dt;
			normal[1][0] = x;
			normal[1][1] = y;
			normal[1][2] = z;
			vertex[1][0] = x * fRadius;
			vertex[1][1] = y * fRadius;
			vertex[1][2] = z * fRadius;

			theta = ((j+1) == iSlices) ? 0.0 : (j+1) * dtheta;
			stheta = (float)-sin(theta);
			ctheta = (float)cos(theta);

			x = stheta * srho;
			y = ctheta * srho;
			z = crho;

			s += ds;
			texture[2][0] = s;
			texture[2][1] = t;
			normal[2][0] = x;
			normal[2][1] = y;
			normal[2][2] = z;
			vertex[2][0] = x * fRadius;
			vertex[2][1] = y * fRadius;
			vertex[2][2] = z * fRadius;

			x = stheta * srhodrho;
			y = ctheta * srhodrho;
			z = crhodrho;

			texture[3][0] = s;
			texture[3][1] = t - dt;
			normal[3][0] = x;
			normal[3][1] = y;
			normal[3][2] = z;
			vertex[3][0] = x * fRadius;
			vertex[3][1] = y * fRadius;
			vertex[3][2] = z * fRadius;

			sphereMeshAddTriangle(vertex, normal, texture);

			// Rearragne for next triangle
			vertex[0][0] = vertex[1][0];
			vertex[0][1] = vertex[1][1];
			vertex[0][2] = vertex[1][2];
			normal[0][0] = normal[1][0];
			normal[0][1] = normal[1][1];
			normal[0][2] = normal[1][2];
			texture[0][0] = texture[1][0];
			texture[0][1] = texture[1][1];

			vertex[1][0] = vertex[3][0];
			vertex[1][1] = vertex[3][1];
			vertex[1][2] = vertex[3][2];
			normal[1][0] = normal[3][0];
			normal[1][1] = normal[3][1];
			normal[1][2] = normal[3][2];
			texture[1][0] = texture[3][0];
			texture[1][1] = texture[3][1];

			sphereMeshAddTriangle(vertex, normal, texture);
		}
		t -= dt;
	}

	// reusing above generated vertices
	for (int i = 0; i < MAX_SPOT_LIGHTS; i++)
	modelMeshPrepareToDraw(i);

	// after sending data to GPU, now we can free our arrays
	cleanupSphereMeshData();
}

void modelMeshPrepareToDraw(int index)
{
	// code
	// vao
	glGenVertexArrays(1, &vao_sphere[index]);
	glBindVertexArray(vao_sphere[index]);
	// position
	glGenBuffers(1, &vbo_sphere_position[index]);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_sphere_position[index]);
	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) *  numVertices, &verts[0], GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// normal
	glGenBuffers(1, &vbo_sphere_normal[index]);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_sphere_normal[index]);
	glBufferData(GL_ARRAY_BUFFER, 3 * sizeof(float) * numVertices, &norms[0], GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_NORMALS, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMALS);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
    // texture
	glGenBuffers(1, &vbo_sphere_texture[index]);
	glBindBuffer(GL_ARRAY_BUFFER, vbo_sphere_texture[index]);
	glBufferData(GL_ARRAY_BUFFER, 2 * sizeof(float) * numVertices, &texCoords[0], GL_STATIC_DRAW);
	glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
	glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	// elements
	glGenBuffers(1, &vbo_sphere_element[index]);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_sphere_element[index]);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 3 * sizeof(int) * numElements, &elements[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	glBindVertexArray(0);
}	

void sphereMeshAddTriangle(float single_vertex[][3], float single_normal[][3], float single_texture[][2])
{   
    void normalizeVector(float[]);
    int isFoundIdentical(float, float, float);

	// variable dclarations
	const float diff = 0.00001f;
	int i, j;

	// code
	// normals should be of unit length	
	normalizeVector(single_normal[0]);
	normalizeVector(single_normal[1]);
	normalizeVector(single_normal[2]);
					
	for (i = 0; i < 3; i++)
	{
		for (j = 0; j < numVertices; j++) //for the first ever iteration of 'j', numVertices will be 0 because of it's initialization in the parameterized constructor
		{
			if (isFoundIdentical(verts[j * 3], single_vertex[i][0], diff) &&
				isFoundIdentical(verts[(j * 3) + 1], single_vertex[i][1], diff) &&
				isFoundIdentical(verts[(j * 3) + 2], single_vertex[i][2], diff) &&
								
				isFoundIdentical(norms[j * 3], single_normal[i][0], diff) &&
				isFoundIdentical(norms[(j * 3) + 1], single_normal[i][1], diff) &&
				isFoundIdentical(norms[(j * 3) + 2], single_normal[i][2], diff) &&
								
				isFoundIdentical(texCoords[j * 2], single_texture[i][0], diff) &&
				isFoundIdentical(texCoords[(j * 2) + 1], single_texture[i][1], diff))
				{	
					elements[numElements] = j;
					numElements++;
					break;
				}
		}

		//If the single vertex, normal and texture do not match with the given, then add the corressponding triangle to the end of the list
		if (j == numVertices && numVertices < maxElements && numElements < maxElements)
		{
			verts[numVertices * 3] = single_vertex[i][0];
			verts[(numVertices * 3) + 1] = single_vertex[i][1];
			verts[(numVertices * 3) + 2] = single_vertex[i][2];

			norms[numVertices * 3] = single_normal[i][0];
			norms[(numVertices * 3) + 1] = single_normal[i][1];
			norms[(numVertices * 3) + 2] = single_normal[i][2];

			texCoords[numVertices * 2] = single_texture[i][0];
			texCoords[(numVertices * 2) + 1] = single_texture[i][1];

			elements[numElements] = numVertices; // adding index to the end of the list of elements/indices
			numElements++;   // incrementing the 'end' of the list
			numVertices++;   // incrementing count of of vertices
		}
	}
}

int isFoundIdentical(float val1, float val2, float diff)
{
	// code
	if (fabs(val1 - val2) < diff)
		return 1;
	else
		return 0;
}

void normalizeVector(float v[])
{
	// code

	// square the vector length
	float squaredVectorLength = (v[0] * v[0]) + (v[1] * v[1]) + (v[2] * v[2]);

	// get square root of above 'squared vector length'
	float squaredRootOfSquareVectorLength = (float)sqrt(squaredVectorLength);

	// scale the vector with 1/squareRootOfSquaredVectorLength
	v[0] = v[0] * (float)1.0/squaredRootOfSquareVectorLength;
	v[1] = v[1] * (float)1.0/squaredRootOfSquareVectorLength;
	v[2] = v[2] * (float)1.0/squaredRootOfSquareVectorLength;
}

void sphereMeshAllocate(int numIndices)
{
	void cleanupSphereMeshData(void);

	// code
	// first cleanup if not initially empty
	cleanupSphereMeshData();

	maxElements = numIndices;
	numElements = 0;
	numVertices = 0;

	int iNumIndices = numIndices/3;
	// allocate size of the array dynamically
	elements  = (int *)malloc(iNumIndices * 3 * sizeof(int)); // 3 is x, y, z and
	verts     = (float *)malloc(iNumIndices * 3 * sizeof(float)); // 3 is x, y, z
	norms     = (float *)malloc(iNumIndices * 3 * sizeof(float)); // 3 is x, y, z
	texCoords = (float *)malloc(iNumIndices * 2 * sizeof(float)); // 2 is s, t
}

int getIndexCount()
{
	// code
	return (numElements);
}

int getVertexCount()
{
	// code
	return (numVertices);
}

void cleanupSphereMeshData(void)
{
	if (elements != NULL)
	{	
		free(elements);
		elements = NULL;
	}

	if (verts != NULL)
	{
		free(verts);
		verts = NULL;
	}

	if (norms != NULL)
	{
		free(norms);
		norms = NULL;
	}

	if (texCoords != NULL)
	{
		free(texCoords);
		texCoords = NULL;
	}
}

void deleteSphere(void)
{
	for (int i = 0; i < MAX_SPOT_LIGHTS; i++)
	{
		if (vao_sphere[i])
		{
			glDeleteVertexArrays(1, &vao_sphere[i]);
			vao_sphere[i] = 0;
		}

		if (vbo_sphere_position[i])
		{
			glDeleteBuffers(1, &vbo_sphere_position[i]);
			vbo_sphere_position[i] = 0;
		}

		if (vbo_sphere_element[i])
		{
			glDeleteBuffers(1, &vbo_sphere_element[i]);
			vbo_sphere_element[i] = 0;
		}

		if (vbo_sphere_normal[i])
		{
			glDeleteBuffers(1, &vbo_sphere_normal[i]);
			vbo_sphere_normal[i] = 0;
		}

		if (vbo_sphere_texture[i])
		{
			glDeleteBuffers(1, &vbo_sphere_texture[i]);
			vbo_sphere_texture[i] = 0;
		}
	}
}

#endif SPHERE_H