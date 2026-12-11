/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */


#ifndef ENVMAP_H
#define ENVMAP_H

GLuint mEnvMapTexture;

int mEnvMapWidth, mEnvMapHeight; // width and height of env map
float* mEnvMapPixels;

float mInvGamma; // inverse gamma
float mLMax; // maximum luminance
float mRotationAngle;     // envmap rotation around y axis           

#define MAX_LINE 1024 


GLvoid createTextureFromLoadedPFM(GLvoid)
{
   // texture for blurred envmap
   glGenTextures (1, &mEnvMapTexture);
   glBindTexture (GL_TEXTURE_2D, mEnvMapTexture);
   glTexImage2D (GL_TEXTURE_2D, 0, GL_RGB32F, mEnvMapWidth, mEnvMapHeight, 0, GL_RGB, GL_FLOAT, mEnvMapPixels);
   //glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
   //glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
   glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
   glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
   glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
   glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
   glBindTexture(GL_TEXTURE_2D, 0);    
}

// from SSDO Demo
// load hdr image in PFM format
GLint loadPFM(std::string fileName)
{
   
   // Clean up before loading
   if(mEnvMapPixels)
      free(mEnvMapPixels);
   if(glIsTexture(mEnvMapTexture))
      glDeleteTextures(1, &mEnvMapTexture);

   // init some variables 
   char imageformat[ MAX_LINE ]; 
   float f[1]; 

   // open the file handle  
   FILE* infile = fopen( fileName.c_str(), "rb" ); 

   if ( infile == NULL )
   { 
      fprintf(gpFile, "Error loading %s !\n",fileName.c_str()); 
      return -1; 
   } 

   // read the header  
   fscanf( infile," %s %d %d ", &imageformat, &mEnvMapWidth, &mEnvMapHeight ); 

   // set member variables 
   // assert( width > 0 && height > 0 ); 
   //fprintf(gpFile, "Image format %s Width %d Height %d\n",imageformat, mEnvMapWidth, mEnvMapHeight ); 

   mEnvMapPixels = (float*) (malloc(mEnvMapWidth * mEnvMapHeight * 3 * sizeof(float))); 

   // go ahead with the data 
   fscanf( infile,"%f", &f[0] ); 
   fgetc( infile ); 

   float red, green, blue; 

   float *p = mEnvMapPixels; 
   mLMax = 0.0f;
   // read the values and store them 
   for ( int j = 0; j < mEnvMapHeight ; j++ )  { 
      for ( int i = 0; i < mEnvMapWidth ; i++ )  { 

         fread( f, 4, 1, infile ); 
         red = f[0]; 

         fread( f, 4, 1, infile ); 
         green = f[0]; 

         fread( f, 4, 1, infile ); 
         blue = f[0]; 

         *p++ = red; 
         *p++ = green; 
         *p++ = blue; 

         float L = (red + green + blue) / 3.0f; 
         if (L > mLMax) 
            mLMax = L; 
      } 
   }
   // debug
   //fprintf(gpFile, "Loading Envmap finished\n"); 
   //fprintf(gpFile, "Maximum luminance: %f\n", mLMax); 

   mInvGamma = 1.0f / 2.2f; 

   createTextureFromLoadedPFM();

   return 0;

}

GLint PrepareEnvMap(GLvoid)
{
   mEnvMapPixels  = 0;
   mRotationAngle = 0.0f;

   return loadPFM("./media/images/KitchenMediumBlurred.pfm");
}


GLvoid rotateEnvMap(GLfloat dx)
{
   mRotationAngle += dx;
   if(mRotationAngle > 2.0f * F_PI)
      mRotationAngle -= 2 * F_PI;
}

GLuint envMapGetTexture() { return mEnvMapTexture; }

GLfloat envMapGetRotationAngle() { return mRotationAngle; }

GLvoid deleteEnvMap(GLvoid)
{
   if (glIsTexture(mEnvMapTexture))
   {
      glDeleteTextures(1, &mEnvMapTexture);
      mEnvMapTexture = 0;
   }
}

#endif