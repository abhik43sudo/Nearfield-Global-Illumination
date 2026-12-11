/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef IMAGE_H
#define IMAGE_H

#define DEMO_MAX_FILENAME 512 // max length of file name
#define DEMO_MAX_FILEPATH 4096 // max length of file path 

#define FOURCC(c0, c1, c2, c3) (c0 | (c1 << 8) | (c2 << 16) | (c3 << 24))

enum texFormats 
{
  TEX_FORMAT_NONE             = 0,
  TEX_FORMAT_A8               = 1,
  TEX_FORMAT_I8               = 2,
  TEX_FORMAT_IA8              = 3,
  TEX_FORMAT_BGR8             = 4,
  TEX_FORMAT_BGR8_SRGB        = 5,
  TEX_FORMAT_BGRA8            = 6,
  TEX_FORMAT_BGRA8_SRGB       = 7,
  TEX_FORMAT_RGB8             = 8,
  TEX_FORMAT_RGB32            = 9,
  TEX_FORMAT_RGBA8            = 10,
  TEX_FORMAT_RGBA8_SRGB       = 11,
  TEX_FORMAT_RGBA32  		      = 12,
  TEX_FORMAT_I16     		      = 13,
  TEX_FORMAT_IA16    		      = 14,
  TEX_FORMAT_I32     		      = 15,
  TEX_FORMAT_RGB16   		      = 16,
  TEX_FORMAT_RGBA16  		      = 17,
  TEX_FORMAT_RGB16F  		      = 18,
  TEX_FORMAT_RGBA16F 		      = 19,
  TEX_FORMAT_RGB32F  		      = 20,
  TEX_FORMAT_RGBA32F 		      = 21,
  TEX_FORMAT_I16F    		      = 22,
  TEX_FORMAT_RG16F   		      = 23, 
  TEX_FORMAT_I32F    		      = 24,
  TEX_FORMAT_IA32F   		      = 25,
  TEX_FORMAT_UV8     		      = 26,
  TEX_FORMAT_UVWQ8   		      = 27,
  TEX_FORMAT_UV16    		      = 28,
  TEX_FORMAT_UVWQ16  		      = 29,
  TEX_FORMAT_DEPTH16 		      = 30,
  TEX_FORMAT_DEPTH24_STENCIL8 = 31,
  TEX_FORMAT_RGB332  		      = 32,
  TEX_FORMAT_RGB565  		      = 33,
  TEX_FORMAT_RGB5A1  		      = 34,
  TEX_FORMAT_RGB10A2 		      = 35,
  TEX_FORMAT_UV5L6   		      = 36,
  TEX_FORMAT_UVW10A2 		      = 37,
  TEX_FORMAT_DXT1    		      = 38,
  TEX_FORMAT_DXT1_SRGB        = 39,
  TEX_FORMAT_DXT3             = 40,
  TEX_FORMAT_DXT3_SRGB        = 41,
  TEX_FORMAT_DXT5             = 42,
  TEX_FORMAT_DXT5_SRGB        = 43,
  TEX_FORMAT_ATI1N   		      = 44,
  TEX_FORMAT_ATI2N   		      = 45
};

#pragma pack (push, 1)

struct DdsPixelFormat
{
  unsigned int dwSize;
  unsigned int dwFlags;
  unsigned int dwFourCC;
  unsigned int dwRGBBitCount;
  unsigned int dwRBitMask;
  unsigned int dwGBitMask;
  unsigned int dwBBitMask;
  unsigned int dwRGBAlphaBitMask; 
};

struct DdsCaps
{
  unsigned int dwCaps1;
  unsigned int dwCaps2;
  unsigned int Reserved[2];
};

struct DdsHeader 
{
  unsigned int dwMagic;
  unsigned int dwSize;
  unsigned int dwFlags;
  unsigned int dwHeight;
  unsigned int dwWidth;
  unsigned int dwPitchOrLinearSize;
  unsigned int dwDepth; 
  unsigned int dwMipMapCount;
  unsigned int dwReserved[11];
  DdsPixelFormat ddpfPixelFormat;
  DdsCaps ddsCaps;
  unsigned int dwReserved2;
};

#pragma pack (pop)

// Image
//

  char name[DEMO_MAX_FILENAME]; 
  unsigned char *idata;
  unsigned int width, height, depth;
  unsigned int numMipMaps;
  texFormats format;

  unsigned int GetImageWidth(unsigned int mipMapLevel=0) ;

  unsigned int GetImageHeight(unsigned int mipMapLevel=0) ;

  unsigned int GetImageDepth(unsigned int mipMapLevel=0) ;

  unsigned int GetImagePitch(unsigned int mipMapLevel=0) ;

  bool IsImage1D() 
  { 
    return ((height == 1) && (depth == 1));
  }

  bool IsImage2D() 
  { 
    return ((height > 1) && (depth == 1)); 
  }

  bool IsImage3D() 
  { 
    return (depth > 1); 
  }

  bool IsImageCube()  
  { 
    return (depth == 0); 
  }

  bool IsImageCompressed() 
  {
    return (format >= TEX_FORMAT_DXT1);
  }

  texFormats GetImageFormat() 
  {
    return format;
  }

  unsigned int GetImageNumMipMaps() 
  {
    return numMipMaps;
  }

  unsigned int GetImageSize(unsigned int firstMipMap, unsigned int numMipMapLevels=1) ;

  unsigned char *GetImageData(unsigned int mipMapLevel=0) ;

  char* GetImageName() 
  {
    return name;
  }

  static unsigned int GetBytesPerPixel(texFormats texFormat);

  static unsigned int GetBytesPerChannel(texFormats texFormat);

  static unsigned int GetChannelCount(texFormats texFormat); 

  static bool IsSrgbFormat(texFormats texFormat);

  static texFormats ConvertToSrgbFormat(texFormats texFormat);

  static texFormats ConvertFromSrgbFormat(texFormats texFormat);


// only not compressed formats
static const unsigned int bytesPerPixel[] = 
{
  0,
  1, 1, 2, 3, 3, 4, 4, 3, 12, // Unsigned formats
  4, 4, 16, 2, 4, 4, 6, 8,
  6, 8, 12, 16,               // Float formats
  2, 4, 4, 8,
  2, 4, 4, 8,                 // Signed formats
  2, 4,                       // Depth formats
  1, 2, 2, 4, 2, 4            // Packed formats
};

// only plain formats 
static const unsigned int bytesPerChannel[] = 
{
  0,
  1, 1, 1, 1, 1, 1, 1, 1, 4,  // Unsigned formats
  1, 1, 4, 2, 2, 4, 2, 2,
  2, 2, 4, 4,                 // Float formats
  2, 2, 4, 4,
  1, 1, 2, 2                  // Signed formats
};

static const unsigned int channelCount[] = 
{
  0,
  1, 1, 2, 3, 3, 4, 4, 3, 3,  // Unsigned formats
  4, 4, 4, 1, 2, 1, 3, 4,
  3, 4, 3, 4,                 // Float formats
  1, 2, 1, 2,
  2, 4, 2, 4,                 // Signed formats
  1, 1,                       // Depth formats
  3, 3, 4, 4, 3, 4,           // Packed formats
  3, 3, 4, 4, 4, 4, 1, 2      // Compressed formats
};

void ReleaseImage()
{
  SAFE_DELETE_ARRAY(idata);
}

bool LoadImage(const char *fileName)
{
  // code

  strcpy(name, fileName);

  FILE *file = NULL;
  fopen_s(&file, fileName, "rb");
  if(!file)
    return false;

  DdsHeader header;
  fread(&header, sizeof(header), 1, file);
  if(header.dwMagic != FOURCC('D', 'D', 'S', ' '))
  {
    fclose(file);
    return false;
  }

  width = header.dwWidth;
  height = header.dwHeight;
  depth = header.dwDepth;
  numMipMaps = header.dwMipMapCount;
  if(header.ddsCaps.dwCaps2 & 0x00000200)
    depth = 0;
  else if(depth == 0) 
    depth = 1;
  if(numMipMaps == 0) 
    numMipMaps = 1;

  switch(header.ddpfPixelFormat.dwFourCC)
  {
  case FOURCC('D', 'X', 'T', '1'):
    format = TEX_FORMAT_DXT1;
    break;
  case FOURCC('D', 'X', 'T', '3'):
    format = TEX_FORMAT_DXT3;
    break;
  case FOURCC('D', 'X', 'T', '5'):
    format = TEX_FORMAT_DXT5;
    break;
  case FOURCC('A', 'T', 'I', '1'):
    format = TEX_FORMAT_ATI1N;
    break;
  case FOURCC('A', 'T', 'I', '2'):
    format = TEX_FORMAT_ATI2N;
    break;
  case 34:
    format = TEX_FORMAT_RG16F;
    break;
  case 36:
    format = TEX_FORMAT_RGBA16;
    break;
  case 113:
    format = TEX_FORMAT_RGBA16F;
    break;
  case 116:
    format = TEX_FORMAT_RGBA32F;
    break;
  default:
    switch(header.ddpfPixelFormat.dwRGBBitCount)
    {
    case 8:
      if(header.ddpfPixelFormat.dwRBitMask == 0xE0)
        format = TEX_FORMAT_RGB332;
      else 
        format = TEX_FORMAT_I8;
      break;
    case 16:
      if(header.ddpfPixelFormat.dwRGBAlphaBitMask)
      {
        if(header.ddpfPixelFormat.dwRGBAlphaBitMask == 0x8000)
          format = TEX_FORMAT_RGB5A1;
        else 
          format = TEX_FORMAT_IA8;
      } 
      else
      {
        if(header.ddpfPixelFormat.dwBBitMask == 0x1F)
          format = TEX_FORMAT_RGB565;
        else 
          format = TEX_FORMAT_I16;
      }
      break;
    case 24:
      format = TEX_FORMAT_BGR8;
      break;
    case 32:
      if(header.ddpfPixelFormat.dwRBitMask == 0x3FF00000)
        format = TEX_FORMAT_RGB10A2;
      else
        format = TEX_FORMAT_BGRA8;
      break;
    default:
      fclose(file);
      return false;
    }
  }

  unsigned int size = GetImageSize(0, numMipMaps);
  idata = new unsigned char[size];
  if(!idata)
  {
    fclose(file);
    return false;
  }

  if(IsImageCube())
  {
    for(unsigned int face=0; face<6; face++)
    {
      for(unsigned int mipMapLevel=0; mipMapLevel<numMipMaps; mipMapLevel++)
      {
        unsigned int faceSize = GetImageSize(mipMapLevel)/6;
        unsigned char *src = GetImageData(mipMapLevel)+(face*faceSize);
        fread(src, 1, faceSize, file);
      }
    }
  } 
  else 
  {
    fread(idata, 1, size, file);
  }

  return true;
}

unsigned int GetImageWidth(unsigned int mipMapLevel)
{
  unsigned int a = width >> mipMapLevel;
  return (a==0)? 1 : a;
}

unsigned int GetImageHeight(unsigned int mipMapLevel)
{
  unsigned int a = height >> mipMapLevel;
  return (a==0)? 1 : a;
}

unsigned int GetImageDepth(unsigned int mipMapLevel)
{
  unsigned int a = depth >> mipMapLevel;
  return (a==0)? 1 : a;
}

unsigned int GetImagePitch(unsigned int mipMapLevel)
{
  if(!IsImageCompressed())
  {
    unsigned int w = GetImageWidth(mipMapLevel);
    return (w*bytesPerPixel[format]);
  }
  else
  {
    unsigned int bytesPerBlock;
    if((format == TEX_FORMAT_DXT1) || (format == TEX_FORMAT_ATI1N)) 
      bytesPerBlock = 8;
    else
      bytesPerBlock = 16;
    unsigned int w = GetImageWidth(mipMapLevel);
    w += 3;
    w >>= 2;
    return (w*bytesPerBlock);
  }
}

unsigned int GetImageSize(unsigned int firstMipMap, unsigned int numMipMapLevels)
{
  unsigned int w = GetImageWidth(firstMipMap);
  unsigned int h = GetImageHeight(firstMipMap);
  unsigned int d = IsImageCube() ? 1 : GetImageDepth(firstMipMap);
  unsigned int size = 0;
  while(numMipMapLevels)
  {
    if(IsImageCompressed())
      size += ((w + 3) >> 2) * ((h + 3) >> 2) * d;
    else 
      size += w * h * d;
    if((w == 1) && (h == 1) && (d == 1)) 
      break;
    if(w > 1) 
      w >>= 1;
    if(h > 1)
      h >>= 1;
    if(d > 1) 
      d >>= 1;
    numMipMapLevels--;
  }
  if(IsImageCompressed())
  {
    unsigned int bytesPerBlock;
    if((format == TEX_FORMAT_DXT1) || (format == TEX_FORMAT_ATI1N)) 
      bytesPerBlock = 8;
    else
      bytesPerBlock = 16;
    size *= bytesPerBlock;
  }
  else
  {
    size *= bytesPerPixel[format];
  }
  if(IsImageCube()) 
    size *= 6;

  return size;
}

unsigned char *GetImageData(unsigned int mipMapLevel)
{
  return (mipMapLevel<numMipMaps)? (idata+GetImageSize(0, mipMapLevel)) : NULL;
}

unsigned int GetBytesPerPixel(texFormats texFormat)
{
  //assert(texFormat < TEX_FORMAT_DXT1);
  return bytesPerPixel[texFormat];
}

unsigned int GetBytesPerChannel(texFormats texFormat)
{
  //assert(texFormat <= TEX_FORMAT_UVWQ16);
  return bytesPerChannel[texFormat];
}

unsigned int GetChannelCount(texFormats texFormat)
{
  return channelCount[texFormat]; 
}

bool IsSrgbFormat(texFormats texFormat)
{
  return((texFormat == TEX_FORMAT_BGR8_SRGB) || (texFormat == TEX_FORMAT_BGRA8_SRGB) || (texFormat == TEX_FORMAT_RGBA8_SRGB) ||
         (texFormat == TEX_FORMAT_DXT1_SRGB) || (texFormat == TEX_FORMAT_DXT3_SRGB) || (texFormat == TEX_FORMAT_DXT5_SRGB));
}

texFormats ConvertToSrgbFormat(texFormats texFormat)
{
  if(IsSrgbFormat(texFormat))
  {
    return texFormat;
  }
  else if((texFormat == TEX_FORMAT_BGR8) || (texFormat == TEX_FORMAT_BGRA8) || (texFormat == TEX_FORMAT_RGBA8) ||
          (texFormat == TEX_FORMAT_DXT1) || (texFormat == TEX_FORMAT_DXT3) || (texFormat == TEX_FORMAT_DXT5))
  {
    return ((texFormats)(texFormat+1));
  }
  else
  {
    return TEX_FORMAT_NONE;
  }
}

texFormats ConvertFromSrgbFormat(texFormats texFormat)
{
  if((texFormat == TEX_FORMAT_BGR8) || (texFormat == TEX_FORMAT_BGRA8) || (texFormat == TEX_FORMAT_RGBA8) ||
     (texFormat == TEX_FORMAT_DXT1) || (texFormat == TEX_FORMAT_DXT3) || (texFormat == TEX_FORMAT_DXT5))
  {
    return texFormat;
  }
  else if(IsSrgbFormat(texFormat))
  {
    return ((texFormats)(texFormat-1));
  }
  else
  {
    return TEX_FORMAT_NONE;
  }
}

#endif
