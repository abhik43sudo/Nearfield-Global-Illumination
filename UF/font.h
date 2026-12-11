/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef FONT_H
#define FONT_H



#define CURRENT_FONT_VERSION    1
#define FONT_MAX_TEXT_LENGTH    1024 // max length of text, which can be each time printed
#define FONT_MAX_VERTEX_COUNT   4096 // max number of vertices, that font can render

#define NUM_RENDER_STATES 27 // number of render-states that can be specified in material file

enum blendOptions
{
  ZERO_BLEND=GL_ZERO, 
  ONE_BLEND=GL_ONE,
  SRC_COLOR_BLEND=GL_SRC_COLOR,
  INV_SRC_COLOR_BLEND=GL_ONE_MINUS_SRC_COLOR, 
  DST_COLOR_BLEND=GL_DST_COLOR, 
  INV_DST_COLOR_BLEND=GL_ONE_MINUS_DST_COLOR,
  SRC_ALPHA_BLEND=GL_SRC_ALPHA,
  INV_SRC_ALPHA_BLEND=GL_ONE_MINUS_SRC_ALPHA, 
  DST_ALPHA_BLEND=GL_DST_ALPHA, 
  INV_DST_ALPHA_BLEND=GL_ONE_MINUS_DST_ALPHA, 
  CONST_COLOR_BLEND=GL_CONSTANT_COLOR, 
  INV_CONST_COLOR_BLEND=GL_ONE_MINUS_CONSTANT_COLOR, 
  CONST_ALPHA_BLEND=GL_CONSTANT_ALPHA, 
  INV_CONST_ALPHA_BLEND=GL_ONE_MINUS_CONSTANT_ALPHA,
  SRC_ALPHA_SAT_BLEND=GL_SRC_ALPHA_SATURATE,
  SRC1_COLOR_BLEND=GL_SRC1_COLOR,
  INV_SRC1_COLOR_BLEND=GL_ONE_MINUS_SRC1_COLOR,
  SRC1_ALPHA_BLEND=GL_SRC1_ALPHA,
  INV_SRC1_ALPHA_BLEND=GL_ONE_MINUS_SRC1_ALPHA
};

enum blendOps
{ 
  ADD_BLEND_OP=GL_FUNC_ADD,
  SUBTRACT_BLEND_OP=GL_FUNC_SUBTRACT,
  REV_SUBTRACT_BLEND_OP=GL_FUNC_REVERSE_SUBTRACT,
  MIN_BLEND_OP=GL_MIN,
  MAX_BLEND_OP=GL_MAX
};

enum comparisonFuncs
{
  NEVER_COMP_FUNC=GL_NEVER,
  LESS_COMP_FUNC=GL_LESS,
  LEQUAL_COMP_FUNC=GL_LEQUAL,
  EQUAL_COMP_FUNC=GL_EQUAL,
  GREATER_COMP_FUNC=GL_GREATER,
  NOTEQUAL_COMP_FUNC=GL_NOTEQUAL,
  GEQUAL_COMP_FUNC=GL_GEQUAL,
  ALWAYS_COMP_FUNC=GL_ALWAYS
};

enum stencilOps
{
  KEEP_STENCIL_OP=GL_KEEP,
  ZERO_STENICL_OP=GL_ZERO,
  REPLACE_STENCIL_OP=GL_REPLACE,
  INCR_SAT_STENCIL_OP=GL_INCR,
  DECR_SAT_STENCIL_OP=GL_DECR,
  INVERT_STENICL_OP=GL_INVERT,
  INCR_STENCIL_OP=GL_INCR_WRAP,
  DECR_STENCIL_OP=GL_DECR_WRAP
};

enum fillModes
{
  SOLID_FILL=GL_FILL,
  WIREFRAME_FILL=GL_LINE
};

enum cullModes
{
  NONE_CULL=0,
  FRONT_CULL=GL_FRONT, 
  BACK_CULL=GL_BACK 
};

struct BlendDesc
{
   blendOptions srcColorBlend;
   blendOptions dstColorBlend;
   blendOps blendColorOp;
   blendOptions srcAlphaBlend;
   blendOptions dstAlphaBlend;
   blendOps blendAlphaOp;	
   glm::vec4 constBlendColor;
   unsigned char colorMask;
   bool blend;   
};

struct DepthStencilDesc
{
    comparisonFuncs depthFunc;
    unsigned int stencilRef;
    unsigned int stencilMask;
    stencilOps stencilFailOp;
    stencilOps stencilDepthFailOp;
    stencilOps stencilPassOp;
    comparisonFuncs stencilFunc;
    bool depthTest;
    bool depthMask;
    bool stencilTest;    
};

struct RasterizerDesc
{
    fillModes fillMode;
    cullModes cullMode;
    float depthBias;
    float slopeScaledDepthBias;
    unsigned int numClipPlanes;
    bool scissorTest;
    bool multisampleEnable;
};

struct Color
{
    float r, g, b, a;

    Color()
    {
        r = g = b = a = 0.0f;
    }

    Color(float r, float g, float b, float a=1.0f)
    {
        this->r = r;
        this->g = g;
        this->b = b;
        this->a = a;
    }
    
    Color operator* (float scalar)
    {	
        return Color(r*scalar, g*scalar, b*scalar, a*scalar); 	
    }
};


struct FontMaterial
{
    unsigned int        colorTexture;
    unsigned int        normalTexture;
    unsigned int        specularTexture;
    RasterizerDesc      rasterDesc;
    DepthStencilDesc    depthStencilDesc;
    BlendDesc           blendDesc;
    GLuint              shader;
};

struct OGL_TexFormat
{
  GLint  internalFormat; // internal OpenGL texture-format
  GLenum srcFormat; // format of source-image
  GLenum srcType; // data-type of source-image
};

char fname[DEMO_MAX_FILENAME];
FontMaterial *fontMaterial;

unsigned int textureWidth, textureHeight;	// width/ height of font-texture
unsigned int fontHeight; // height of used font
unsigned int fontSpacing; // spacing of used font
unsigned int numTexCoords; // number of texCoords
float *texCoords; // texCoords for fetching corresponding part for each character from font-texture

GLuint vertexArrayName;

GLuint vertexBufferName; 
char *vertices;
unsigned int vertexSize; // size of 1 vertex
unsigned int currentVertexCount = 0; // current count of vertices 
unsigned int maxVertexCount; // max count of vertices that vertex buffer can handle
bool dynamic;

GLenum target;

static const OGL_TexFormat oglTexFormats[] = 
{
    0, 0, 0,  // 0
    GL_ALPHA8, GL_ALPHA, GL_UNSIGNED_BYTE, // 1
    GL_R8, GL_LUMINANCE, GL_UNSIGNED_BYTE, // 2
    GL_RG8, GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, // 3
    GL_RGB8, GL_BGR, GL_UNSIGNED_BYTE, // 4
    GL_SRGB8, GL_BGR, GL_UNSIGNED_BYTE, // 5
    GL_RGBA8,	GL_BGRA, GL_UNSIGNED_BYTE, // 6
    GL_SRGB8_ALPHA8,	GL_BGRA, GL_UNSIGNED_BYTE, // 7
    GL_RGB8, GL_RGB, GL_UNSIGNED_BYTE, // 8
    GL_RGB32UI, GL_RGB, GL_UNSIGNED_INT, // 9
    GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, // 10
    GL_SRGB8_ALPHA8, GL_RGBA, GL_UNSIGNED_BYTE, // 11
    GL_RGBA32UI, GL_RGBA, GL_UNSIGNED_INT,  // 12
    GL_R16, GL_LUMINANCE, GL_UNSIGNED_SHORT, // 13
    GL_RG16, GL_LUMINANCE_ALPHA, GL_UNSIGNED_SHORT, // 14
    GL_R32UI, GL_LUMINANCE, GL_UNSIGNED_INT, // 15
    GL_RGB16, GL_RGB, GL_UNSIGNED_SHORT, // 16
    GL_RGBA16, GL_RGBA, GL_UNSIGNED_SHORT, // 17
    GL_RGB16F, GL_RGB, GL_HALF_FLOAT, // 18
    GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT, // 19
    GL_RGB32F, GL_RGB, GL_FLOAT, // 20
    GL_RGBA32F, GL_RGBA, GL_FLOAT, // 21
    GL_R16F, GL_LUMINANCE, GL_HALF_FLOAT, // 22 
    GL_RG16F, GL_LUMINANCE_ALPHA, GL_HALF_FLOAT, // 23
    GL_R32F, GL_LUMINANCE, GL_FLOAT, // 24
    GL_RG32F, GL_LUMINANCE_ALPHA, GL_FLOAT, // 25
    GL_DU8DV8_ATI, GL_DUDV_ATI, GL_BYTE, // 26
    0, 0, 0, // No UVWQ8 support // 27
    0, 0, 0, // No UV16 support // 28
    0, 0, 0, // No UVWQ16 support // 29
    GL_DEPTH_COMPONENT16, GL_DEPTH_COMPONENT, GL_UNSIGNED_SHORT, // 30
    GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, // 31
    GL_R3_G3_B2, GL_RGB, GL_UNSIGNED_BYTE_3_3_2, // 32
    GL_RGB5, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, // 33
    GL_RGB5_A1, GL_RGBA, GL_UNSIGNED_SHORT_5_5_5_1, // 34
    GL_RGB10_A2, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, // 35
    0, 0, 0, // No mixed formats in OpenGL // 36
    0, 0, 0, // 37
    GL_COMPRESSED_RGB_S3TC_DXT1_EXT, 0, 0, // 38
    GL_COMPRESSED_SRGB_S3TC_DXT1_EXT, 0, 0, // 39
    GL_COMPRESSED_RGBA_S3TC_DXT3_EXT, 0, 0, // 40
    GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT, 0, 0, // 41
    GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 0, 0, // 42
    GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT, 0, 0, // 43
    0, 0, 0, // ATI1N not yet supported // 44
    GL_COMPRESSED_LUMINANCE_ALPHA_3DC_ATI, 0, 0 // ATI2N // 45
};

struct MaterialInfo
{
  const char *name; // info as string
  int mode; // info as int
};

// render-states
static MaterialInfo renderStateList[NUM_RENDER_STATES] =
{ 
  "NONE_CULL",NONE_CULL, "FRONT_CULL",FRONT_CULL, "BACK_CULL",BACK_CULL, 
  "ZERO_BLEND",ZERO_BLEND, "ONE_BLEND",ONE_BLEND, "SRC_COLOR_BLEND",SRC_COLOR_BLEND,
  "INV_SRC_COLOR_BLEND",INV_SRC_COLOR_BLEND, "DST_COLOR_BLEND",DST_COLOR_BLEND,
  "INV_DST_COLOR_BLEND",INV_DST_COLOR_BLEND, "SRC_ALPHA_BLEND",SRC_ALPHA_BLEND,
  "INV_SRC_ALPHA_BLEND",INV_SRC_ALPHA_BLEND, "DST_ALPHA_BLEND",DST_ALPHA_BLEND, 
  "INV_DST_ALPHA_BLEND",INV_DST_ALPHA_BLEND, "CONST_COLOR_BLEND",CONST_COLOR_BLEND,
  "INV_CONST_COLOR_BLEND",INV_CONST_COLOR_BLEND, "CONST_ALPHA_BLEND",CONST_ALPHA_BLEND,
  "INV_CONST_ALPHA_BLEND",INV_CONST_ALPHA_BLEND, "SRC_ALPHA_SAT_BLEND",SRC_ALPHA_SAT_BLEND, 
  "SRC1_COLOR_BLEND",SRC1_COLOR_BLEND, "INV_SRC1_COLOR_BLEND",INV_SRC1_COLOR_BLEND,
  "SRC1_ALPHA_BLEND",SRC1_ALPHA_BLEND, "INV_SRC1_ALPHA_BLEND",INV_SRC1_ALPHA_BLEND,
  "ADD_BLEND_OP",ADD_BLEND_OP, "SUBTRACT_BLEND_OP",SUBTRACT_BLEND_OP,
  "REV_SUBTRACT_BLEND_OP",REV_SUBTRACT_BLEND_OP, "MIN_BLEND_OP",MIN_BLEND_OP,    
  "MAX_BLEND_OP",MAX_BLEND_OP
};

// map string into corresponding render-state
#define STR_TO_STATE(str, stateType, state) \
  for(unsigned int i=0; i<NUM_RENDER_STATES; i++) \
    if(strcmp(renderStateList[i].name, str.c_str()) == 0) \
      state = (stateType)renderStateList[i].mode;


enum colorMaskBits
{	
  RED_COLOR_MASK=1,
  GREEN_COLOR_MASK=2,
  BLUE_COLOR_MASK=4,
  ALPHA_COLOR_MASK=8,
  ALL_COLOR_MASK = (RED_COLOR_MASK | GREEN_COLOR_MASK | BLUE_COLOR_MASK | ALPHA_COLOR_MASK)
};

enum attribLocations
{
  POSITION_ATTRIB=0,
  TEXCOORDS_ATTRIB,
  NORMAL_ATTRIB,
  TANGENT_ATTRIB,
  COLOR_ATTRIB
};

// this vertex-type is used by fonts
struct FontVertex
{
  glm::vec3 position;
  glm::vec2 texCoords;
  glm::vec3 color;
}; 

unsigned int LoadFromFile(const char *filename)
{
    // code

    GLuint texture = 0;

    LoadImage(filename);

    const unsigned int width  = GetImageWidth();
    const unsigned int height = GetImageHeight();
    const unsigned int depth  = GetImageDepth();

    format = GetImageFormat();
    if(format == TEX_FORMAT_NONE)
        return false;
    
    const unsigned int numMipMaps = GetImageNumMipMaps();

    if(IsImageCube())
        target = GL_TEXTURE_CUBE_MAP;
    else if(IsImage3D())
        target = GL_TEXTURE_3D;
    else if(IsImage2D())
        target = GL_TEXTURE_2D;
    else
        target = GL_TEXTURE_1D;
    
    glGenTextures(1, &texture);
    glBindTexture(target, texture);

    for(unsigned int i=0; i<GetImageNumMipMaps(); i++)
    {
        if(IsImageCube())
        {
            unsigned int size = GetImageSize(i)/6;
            for(unsigned int j=0; j<6; j++)
            {
                if(IsImageCompressed())
                {
                    glCompressedTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+j, i, oglTexFormats[format].internalFormat,
                    GetImageWidth(i), GetImageHeight(i), 0, size, GetImageData(i)+(j*size));
                }
                else
                {
                    glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+j, i, oglTexFormats[format].internalFormat, GetImageWidth(i), GetImageHeight(i),
                    0, oglTexFormats[format].srcFormat, oglTexFormats[format].srcType, GetImageData(i)+(j*size));
                }
            }
        } 
        else if(IsImage3D())
        {
            if(IsImageCompressed())
            {
                glCompressedTexImage3D(GL_TEXTURE_3D, i, oglTexFormats[format].internalFormat, GetImageWidth(i), GetImageHeight(i),
                GetImageDepth(i), 0, GetImageSize(i), GetImageData(i));
            }
            else
            {
                glTexImage3D(GL_TEXTURE_3D, i, oglTexFormats[format].internalFormat, GetImageWidth(i), GetImageHeight(i), GetImageDepth(i), 0,
                oglTexFormats[format].srcFormat, oglTexFormats[format].srcType, GetImageData(i));
            }
        } 
        else if(IsImage2D())
        {
            if(IsImageCompressed())
            {
                glCompressedTexImage2D(GL_TEXTURE_2D, i, oglTexFormats[format].internalFormat, GetImageWidth(i),
                GetImageHeight(i), 0, GetImageSize(i), GetImageData(i));
            }
            else 
            {
                glTexImage2D(GL_TEXTURE_2D, i, oglTexFormats[format].internalFormat, GetImageWidth(i), GetImageHeight(i), 0,
                oglTexFormats[format].srcFormat, oglTexFormats[format].srcType, GetImageData(i));
            }
        } 
        else  
        {
            if(IsImageCompressed())
            {
                glCompressedTexImage1D(GL_TEXTURE_1D, i, oglTexFormats[format].internalFormat, GetImageWidth(i), 0,
                GetImageSize(i), GetImageData(i));
            }
            else
            {
                glTexImage1D(GL_TEXTURE_1D, i, oglTexFormats[format].internalFormat, GetImageWidth(i), 0,
                oglTexFormats[format].srcFormat, oglTexFormats[format].srcType, GetImageData(i));
            }
        }
    }


    glBindTexture(target, 0);
    
    // debug
    //fprintf(gpFile, "Num Mipmaps - %i\n", numMipMaps);
    //fprintf(gpFile, "File - %s\n", filename);

    ReleaseImage();

    return texture;
}

bool LoadFontTextures(std::ifstream &file, FontMaterial *material)
{
    // code

    std::string str, token;
    file >> token;
    while(true)
    {
        // append for relative path
        std::string path("./media/");

        file >> str;
        if((str == "}") || (file.eof()))
            break;
        else if(str == "ColorTexture")
        {
            file >> str;
            path.append(str);

            if (!(material->colorTexture = LoadFromFile(path.c_str())))
                return false;
        }
        else if(str == "NormalTexture")
        {
            file >> str;
            path.append(str);

            if (!(material->normalTexture = LoadFromFile(path.c_str())))
                return false;
        }
        else if(str == "SpecularTexture")
        { 
            file >> str;
            path.append(str);

            if (!(material->specularTexture = LoadFromFile(path.c_str())))
                return false;
        }
    }
    return true;
}

GLvoid LoadFontRenderStates(std::ifstream &file, FontMaterial *material)
{
    // code
    std::string str, token;
    file >> token;
    while(true)
    {
        file >> str;
        if((str == "}") || (file.eof()))
        break;
        else if(str == "cull")
        {
            file >> str;
            STR_TO_STATE(str, cullModes, material->rasterDesc.cullMode);
        }
        else if(str == "noDepthTest")
            material->depthStencilDesc.depthTest = false;
        else if(str == "noDepthMask")
            material->depthStencilDesc.depthMask = false;
        else if(str == "colorBlend")
        {
            material->blendDesc.blend = true;
            file >> str;
            STR_TO_STATE(str, blendOptions, material->blendDesc.srcColorBlend);
            file >> str;
            STR_TO_STATE(str, blendOptions, material->blendDesc.dstColorBlend);
            file >> str;
            STR_TO_STATE(str, blendOps, material->blendDesc.blendColorOp);
        }
        else if(str == "alphaBlend")
        {
            material->blendDesc.blend = true;
            file >> str;
            STR_TO_STATE(str, blendOptions, material->blendDesc.srcAlphaBlend);
            file >> str;
            STR_TO_STATE(str, blendOptions, material->blendDesc.dstAlphaBlend);
            file >> str;
            STR_TO_STATE(str, blendOps, material->blendDesc.blendAlphaOp);
        }
    }
}

GLuint LoadFontShaders(void)
{
    GLuint program = 0;
    
	GLint iProgramLinkStatus = 0;
	GLint iInfoLogLength     = 0;
	GLchar *szInfoLog        = NULL;

	unsigned int vs = LoadShaders("./media/shaders/font.vs", GL_VERTEX_SHADER);
	if (!vs)
	{
		return 0;
	}

    unsigned int gs = LoadShaders("./media/shaders/font.gs", GL_GEOMETRY_SHADER);
    if (!gs)
    {
        return 0;
    }
    
	unsigned int fs = LoadShaders("./media/shaders/font.fs", GL_FRAGMENT_SHADER);
	if (!fs)
	{
		return 0;
	}

	// shader program
	program = glCreateProgram();

	glAttachShader(program, vs);
    glAttachShader(program, gs);
	glAttachShader(program, fs);

	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &iProgramLinkStatus);
	if (iProgramLinkStatus == GL_FALSE)
	{
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &iInfoLogLength);
		if (iInfoLogLength > 0)
		{
			szInfoLog = (char *)malloc(iInfoLogLength);
			if (szInfoLog != NULL)
			{
				GLsizei written;
				glGetProgramInfoLog(program, iInfoLogLength, &written, szInfoLog);
				fprintf(gpFile, "Base Shader Program Link Log : %s\n", szInfoLog);
				free(szInfoLog);
				return 0;
			}
		}
	}

	glDetachShader(program, vs);
	glDeleteShader(vs);
	vs = 0;
    glDetachShader(program, gs);
    glDeleteShader(gs);
    gs = 0;
	glDetachShader(program, fs);
	glDeleteShader(fs);
	fs = 0;

    return program;
}

bool LoadFontShader(FontMaterial *material)
{
    if(!(material->shader = LoadFontShaders()))
        return false;

    return true;
}

FontMaterial *LoadFontMaterial(char *filename)
{
    // code

    FontMaterial *material = new FontMaterial;

    // initialize with default values
    

    material->rasterDesc.fillMode                   = SOLID_FILL;
    material->rasterDesc.cullMode                   = NONE_CULL;
    material->rasterDesc.depthBias                  = 0.0f;
    material->rasterDesc.slopeScaledDepthBias       = 0.0f;
    material->rasterDesc.numClipPlanes              = 0;
    material->rasterDesc.scissorTest                = false;
    material->rasterDesc.multisampleEnable          = false;

    material->depthStencilDesc.depthFunc            = LEQUAL_COMP_FUNC;
    material->depthStencilDesc.stencilRef           = 0;
    material->depthStencilDesc.stencilMask          = ~0;
    material->depthStencilDesc.stencilFailOp        = KEEP_STENCIL_OP;
    material->depthStencilDesc.stencilDepthFailOp   = INCR_SAT_STENCIL_OP;
    material->depthStencilDesc.stencilPassOp        = INCR_SAT_STENCIL_OP;
    material->depthStencilDesc.stencilFunc          = ALWAYS_COMP_FUNC;
    material->depthStencilDesc.depthTest            = true;
    material->depthStencilDesc.depthMask            = true;
    material->depthStencilDesc.stencilTest          = false;

    material->blendDesc.srcColorBlend               = ONE_BLEND;
    material->blendDesc.dstColorBlend               = ONE_BLEND;
    material->blendDesc.blendColorOp                = ADD_BLEND_OP;
    material->blendDesc.srcAlphaBlend               = ONE_BLEND;
    material->blendDesc.dstAlphaBlend               = ONE_BLEND;
    material->blendDesc.blendAlphaOp                = ADD_BLEND_OP;
    material->blendDesc.colorMask                   = ALL_COLOR_MASK;
    material->blendDesc.blend                       = false;
    

    // append for relative path
    std::string s("./media/");

    std::ifstream file(s.append(filename), std::ios::in);
    if(!file.is_open())
    return NULL;

    std::string str, token;
    file >> str;
    while(!file.eof())
    {
        if (str == "Textures")
        {   
            // Texture
            if (!LoadFontTextures(file, material))
            {
                // error
                // fprintf(gpFile, "Could not load font textures.\n");

                file.close();
                return false;
            }
        }
        else if (str == "RenderStates")
        {
            // RenderStates
            LoadFontRenderStates(file, material);
        }
        else if (str == "Shader")
        {
            // shader
            if (!LoadFontShader(material))
            {
                file.close();
                return false;
            }
        }
        file >> str;
    }
    file.close();

    // Increment for all opaque geometry the stencil buffer. In this way illumination 
    // can be restricted to the area, where actually the scene geometry is located. 
    // On the other hand the sky can be easily rendered to the area, where the stencil 
    // buffer is still left to 0.
    if (!material->blendDesc.blend)
        material->depthStencilDesc.stencilTest = true;

    return material;
}

bool LoadFont(char *filename)
{
    // code

    // load ".font" file
    FILE *file;
    fopen_s(&file, filename, "rb");
    if(!file)
        return false;
    
    // debug
    // fprintf(gpFile, "Font File Path/Name : %s\n", filename);

    // check idString
    char idString[10];
    memset(idString, 0, 10);
    fread(idString, sizeof(char), 9, file);
    if(strcmp(idString, "DEMO_FONT") != 0)
    {
        fclose(file);
        return false;
    }

    // check version
    unsigned int version;
    fread(&version, sizeof(unsigned int), 1, file);
    if(version != CURRENT_FONT_VERSION)
    {
        fclose(file);
        return false;
    }

    // load material
    char fontMaterialName[256];
    fread(fontMaterialName, sizeof(char), 256, file);

    // debug
    // fprintf(gpFile, "Font Material Name : %s\n", fontMaterialName);

    fontMaterial = LoadFontMaterial(fontMaterialName);
    if(!fontMaterial)
    {
        fclose(file);
        return false;
    }

    // load font parameters
    fread(&textureWidth,    sizeof(unsigned int), 1, file);
    fread(&textureHeight,   sizeof(unsigned int), 1, file);
    fread(&fontHeight,      sizeof(unsigned int), 1, file);
    fread(&fontSpacing,     sizeof(unsigned int), 1, file);

    // get number of texCoords
    fread(&numTexCoords, sizeof(unsigned int), 1, file);

    // debug
    // fprintf(gpFile, "Number of texcoords %d\n", numTexCoords);

    if(numTexCoords < 1)
    {
        fclose(file);
        return false;
    }

    // load texCoords
    texCoords = new float[numTexCoords];
    if(!texCoords)
    {
        fclose(file);
        return false;
    }
    fread(texCoords, sizeof(float), numTexCoords, file);

    fclose(file);

    // create vertex layout

    glGenVertexArrays(1, &vertexArrayName);
    glBindVertexArray(vertexArrayName);

    glVertexAttribFormat(POSITION_ATTRIB,   3, GL_FLOAT, GL_FALSE, 0);
    glVertexAttribBinding(POSITION_ATTRIB,  0);
    glEnableVertexAttribArray(POSITION_ATTRIB);

    glVertexAttribFormat(TEXCOORDS_ATTRIB,  2, GL_FLOAT, GL_FALSE, 12);
    glVertexAttribBinding(TEXCOORDS_ATTRIB, 0);
    glEnableVertexAttribArray(TEXCOORDS_ATTRIB);

    glVertexAttribFormat(COLOR_ATTRIB,      3, GL_FLOAT, GL_FALSE, 20);
    glVertexAttribBinding(COLOR_ATTRIB,     0);
    glEnableVertexAttribArray(COLOR_ATTRIB);

    glBindVertexArray(0);


    // create dynamic vertex buffer

    vertexSize     = sizeof(FontVertex);
    maxVertexCount = FONT_MAX_VERTEX_COUNT;
    dynamic        = true;

    vertices = new char[vertexSize*maxVertexCount];
    if(!vertices)
        return false;

    glGenBuffers(1, &vertexBufferName);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
    unsigned int arrayObjectSize = vertexSize*maxVertexCount;

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Font Buffer -\n");
    fprintf(gpFile, "------------------------------------\n");
    fprintf(gpFile, "Vertex Size        - %d\n", vertexSize);
    fprintf(gpFile, "Max Vertex Count   - %d\n", maxVertexCount);
    fprintf(gpFile, "Array Object Size  - %d\n", arrayObjectSize);
    fprintf(gpFile, "------------------------------------\n");
    fprintf(gpFile, "\n");*/

    glBufferData(GL_ARRAY_BUFFER, arrayObjectSize, NULL, dynamic);
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    return true;
}

void AddFontVertices(unsigned int numVertices, void *newVertices)
{
    int firstIndex = currentVertexCount;

    currentVertexCount += numVertices;
    memcpy(&vertices[vertexSize*firstIndex], newVertices, vertexSize*numVertices);

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Font Vertices -\n");
    fprintf(gpFile, "------------------------------------\n");
    fprintf(gpFile, "First Index - %d\n", firstIndex);
    fprintf(gpFile, "currentVertexCount - %d\n", currentVertexCount);
    fprintf(gpFile, "Num Vertices - %d\n", numVertices);
    fprintf(gpFile, "Vertex Size - %d\n", vertexSize);
    fprintf(gpFile, "------------------------------------\n");
    fprintf(gpFile, "\n");*/
}

void PrintFont(const glm::vec2 &position, float scale, const Color &color, const char *string, ...)
{
    char str[FONT_MAX_TEXT_LENGTH];
    va_list va;
    if(!string)
        return;
    va_start(va, string);
    unsigned int length = _vscprintf(string, va)+1;
    if(length > FONT_MAX_TEXT_LENGTH) 
    { 
        va_end(va);
        return;
    }
    vsprintf_s(str, string, va);
    va_end(va);

    char *text = str;
    float positionX = position.x;
    float positionY = position.y;
    positionX -= (float)(fontSpacing/fontHeight)+(scale*0.5f);
    const float startX = positionX; 
    float aspectRatio = (float)WindowWidth/(float)WindowHeight;
    const float scaleX = scale;
    const float scaleY = scale*aspectRatio;
    const int maxCharIndex = numTexCoords/4;
    FontVertex vertices[2]; 
    while(*text)
    {
        char c = *text++; 
        if(c == '\n')
        {
        positionX = startX;
        positionY -= ((texCoords[3]-texCoords[1])*textureHeight/(float)fontHeight)*scaleY;
        }
        int charIndex = c-32;
        if((charIndex < 0) || (charIndex >= maxCharIndex))
        continue;
        float tx1 = texCoords[charIndex*4];
        float ty1 = texCoords[charIndex*4+3];
        float tx2 = texCoords[charIndex*4+2];  
        float ty2 = texCoords[charIndex*4+1];
        float width  = ((tx2-tx1)*textureWidth/(float)fontHeight)*scaleX;
        float height = ((ty1-ty2)*textureHeight/(float)fontHeight)*scaleY;
        if(c != ' ')
        {  
            vertices[0].position    = glm::vec3(positionX, positionY, 0.0f);
            vertices[0].texCoords   = glm::vec2(tx1, ty1);
            vertices[0].color       = glm::vec3(color.r, color.g, color.b);
            vertices[1].position    = glm::vec3(positionX+width, positionY+height, 0.0f);
            vertices[1].texCoords   = glm::vec2(tx2, ty2);
            vertices[1].color       = glm::vec3(color.r, color.g, color.b);

            AddFontVertices(2, vertices);
        }

        positionX += width-(2.0f*fontSpacing*scaleX)/(float)fontHeight;
    }
}

void AddFontSurface(void)
{
    // code

    glUseProgram(fontMaterial->shader);

    
    glEnable(GL_BLEND);
    
    glBlendEquationSeparate(fontMaterial->blendDesc.blendColorOp, fontMaterial->blendDesc.blendAlphaOp);
    
    glBlendFuncSeparate(fontMaterial->blendDesc.srcColorBlend, fontMaterial->blendDesc.dstColorBlend, fontMaterial->blendDesc.srcAlphaBlend, fontMaterial->blendDesc.dstAlphaBlend);
    
    glBlendColor(fontMaterial->blendDesc.constBlendColor.x, fontMaterial->blendDesc.constBlendColor.y, fontMaterial->blendDesc.constBlendColor.z, fontMaterial->blendDesc.constBlendColor.w);


    glActiveTexture(GL_TEXTURE0);

    glBindTexture(GL_TEXTURE_2D, fontMaterial->colorTexture);

    glBindSampler(0, trilinearSampler);


    glBindVertexArray(vertexArrayName);

    glBindVertexBuffer(0, vertexBufferName, 0, vertexSize);

    glDrawArrays(GL_LINES, 0, currentVertexCount);


    glDisable(GL_BLEND);

    glUseProgram(0);

    glBindSampler(0, 0);
    
    currentVertexCount = 0;
}

/*void UpdateFontBuffer(void)
{
    if(currentVertexCount > 0)
    {
        glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
        GLvoid* buffer = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
        memcpy(buffer, vertices, vertexSize*currentVertexCount);
        glUnmapBuffer(GL_ARRAY_BUFFER);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        if(dynamic)
        Clear();
    }
}*/

void UpdateFontBuffer(void)
{
    // code

    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferName);
    glBufferData(GL_ARRAY_BUFFER, vertexSize*currentVertexCount, vertices, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void deleteFontBuffer(void)
{
    // code

    if (vertexArrayName)
    {
        glDeleteVertexArrays(1, &vertexArrayName);
        vertexArrayName = 0;
    }

    if (vertexBufferName)
    {
        glDeleteBuffers(1, &vertexBufferName);
        vertexBufferName = 0;
    }

    SAFE_DELETE_ARRAY(texCoords);

    SAFE_DELETE_ARRAY(vertices);
}

#endif
