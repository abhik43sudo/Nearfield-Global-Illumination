/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#pragma once


#define MAX_OBJECTS          2
#define MAX_INSTANCE_OBJECTS 0

bool m_bHasTexCoords;
bool m_bHasNormals;
bool m_bHasAtlasTexcoords;

bool m_bNeedTangents;
bool m_bHasTangents;

struct Triangle
{
    unsigned int vIndices[3];       /* triangle vertex indices */
    unsigned int vnIndices[3];      /* triangle normal indices */
    unsigned int vtIndices[3];      /* triangle texcoord indices*/
    unsigned int vatIndices[3];     /* triangle atlas texcoord indices */
    unsigned int fnIndex;           /* index of triangle facet normal */
    unsigned int mMaterialIndex;
};

typedef vmath::vec3 Vertex;

typedef vmath::vec2 TexCoord;

struct SubGroup
{
    std::string name;
    std::vector<unsigned int> triangles;
    unsigned int stride;
    unsigned int materialIndex;
};

struct Group
{
    std::string name;
    std::vector<SubGroup> subGroup;
};

struct Material
{
  std::string name;             /* name of material */
  int id;
  GLfloat diffuse[4];           /* diffuse component */
  GLfloat ambient[4];           /* ambient component */
  GLfloat specular[4];          /* specular component */
  GLfloat shininess;            /* specular exponent */
  unsigned int index_map_Kd;    ///< index pointing to diffuse color map
  unsigned int index_map_Ks;    ///< index pointing to specular color map
  unsigned int index_map_bump;  ///< index pointing to bump or normal map
  bool has_map_Kd;
  bool has_map_Ks;
  bool has_map_bump;
};

struct Texture
{
    std::string filename;
    GLuint id;
    int width;
    int height;
};

struct BSphere
{
    vec3 _center;
    float _radius;
};

struct Instance
{
    GLfloat                 X;
	GLfloat                 Y;
	GLfloat                 Z;
    GLfloat                 scale;
    GLfloat                 rotationAngleX;
    GLfloat                 rotationAngleY;
    GLfloat                 rotationAngleZ;
};

struct Model
{
    std::vector<Group>      pGroups;
    std::vector<Material>   pMaterials;
    std::vector<Texture>    pTextures;
    GLuint                  vao_model;
    GLuint                  vbo_model_position;
    GLuint                  vbo_model_color;
    GLuint                  vbo_model_normal;
    GLuint                  vbo_model_tangent;
    GLuint                  vbo_model_texture;
    GLuint                  vbo_model_atlas_texture;
    GLuint                  vbo_model_element;
    BSphere                 bsphere;
    GLfloat                 X;
	GLfloat                 Y;
	GLfloat                 Z;
    GLfloat                 scale;
    GLfloat                 rotationAngleX;
    GLfloat                 rotationAngleY;
    GLfloat                 rotationAngleZ;
    GLint                   numInstances;
    std::vector<Instance>   pInstances;
    GLuint                  pAtlasWidth;
    GLuint                  pAtlasHeight;
    GLuint                  pAtlasTexture;
    GLuint                  pNumPixels;
    GLuint                  vao_pixels;
    GLuint                  vbo_pixels_position;
    GLfloat                 AABB[6];
    GLuint                  vao_aabb;
    GLuint                  vbo_position_aabb;
};



struct ModelInstance
{
    GLfloat                 X;
	GLfloat                 Y;
	GLfloat                 Z;
    GLfloat                 scaleX;
	GLfloat                 scaleY;
	GLfloat                 scaleZ;
    GLfloat                 rotationAngleX;
    GLfloat                 rotationAngleY;
    GLfloat                 rotationAngleZ;
};

struct ModelPath
{
    char *path;
};

struct mcontroll
{
	bool modelLocked;
	bool modelInstanceLocked;
	GLint modelIndex;
	GLint modelInstanceIndex;
	bool modelAndInstanceLocked;
	bool X;
	bool Y;
	bool Z;
};

    struct vertex
    {
        float position[3];
        float texCoord[2];
        float normal[3];
        float tangent[4];
        float bitangent[3];
    };

std::vector<Group>          mGroups;
std::vector<Material>       mMaterials;
std::vector<Vertex>         mVertices;
std::vector<Vertex>         mNormals;
std::vector<TexCoord>       mTexcoords;
std::vector<TexCoord>       mAtlasTexCoords;
std::vector<Triangle>       mTriangles;
std::vector<Texture>        mTextures;

std::string mMtlLibName;
std::string mPathModel;
std::string mPathAtlas;    ///< path to this model's atlas (obj file)

// sorted overhead
std::vector<GLfloat>       sVertices;
std::vector<GLfloat>       sNormals;
std::vector<GLfloat>       sMaterials;
std::vector<GLfloat>       sTexcoords;
std::vector<GLfloat>       sAtlasTexcoords;
std::vector<GLuint>        sIndices;
std::vector<GLfloat>       sTangents;

int TotalTriangles;

Model models[MAX_OBJECTS];
