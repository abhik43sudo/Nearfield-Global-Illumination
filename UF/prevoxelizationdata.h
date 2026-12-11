/*
 * Near-Field Global Illumination Using Texture Atlas
 * Copyright (c) 2026 Abhijit Pramod Kulkarni
 *
 * Licensed under the MIT License.
 * See LICENSE for details.
 */



#ifndef PREVOXELIZATION_H
#define PREVOXELIZATION_H



int mVoxelCameraLookAlong;  // 0 = X Axis, 1 = Y Axis, 2 = Z Axis (world space)
int mVoxelTextureResolution;
ivec3 mVoxelGridRes;

void computeVoxelTextureData(float dx, float dy, float dz,
                             float centerX, float centerY, float centerZ,
                             unsigned int requestedXYResolution)
{
    // code

    // debug
    //fprintf(gpFile, "Entering ComputeVoxelTextureData()\n");

    //fprintf(gpFile, "dx %f\n", dx);
    //fprintf(gpFile, "dy %f\n", dy);
    //fprintf(gpFile, "dz %f\n", dz);

    //initializeVoxelCamera();
    
    float lookAlongDim = dz;
    mVoxelCameraLookAlong = 2; // Z

    bool lookAlongShortestDimension = requestedXYResolution >= 128; // 256
    
    if( lookAlongShortestDimension && (dx < lookAlongDim)
    || !lookAlongShortestDimension && (dx > lookAlongDim))
    {
        lookAlongDim = dx;
        mVoxelCameraLookAlong = 0; // X
    }
    if( lookAlongShortestDimension && (dy < lookAlongDim)
    || !lookAlongShortestDimension && (dy > lookAlongDim))
    {
        lookAlongDim = dy;
        mVoxelCameraLookAlong = 1; // Y
    }

    // debug
    //fprintf(gpFile, "Voxel Camera Look Along %d\n", mVoxelCameraLookAlong);

    // voxel length is lookAlongDim / 128.0
    const float voxelLength = lookAlongDim / 128.0f;

    // debug
    //fprintf(gpFile, "Voxel Length %f\n", voxelLength);

    mVoxelGridRes = ivec3(0);
    mVoxelTextureResolution = requestedXYResolution;

    // center of static bounding box (centerX, centerY, centerZ)
    
    float left, right, top, bottom, zNear, zFar;

    // make voxelization frustum a liitle bit bigger than scene bb
    float scaledDx = dx + 2.0f * dx / ( mVoxelCameraLookAlong == 0 ? 128 : mVoxelTextureResolution );
    float scaledDy = dy + 2.0f * dy / ( mVoxelCameraLookAlong == 1 ? 128 : mVoxelTextureResolution );
    float scaledDz = dz + 2.0f * dz / ( mVoxelCameraLookAlong == 2 ? 128 : mVoxelTextureResolution );

    // debug
    //fprintf(gpFile, "Scaled Dx %f\n", scaledDx);
    //fprintf(gpFile, "Scaled Dy %f\n", scaledDy);
    //fprintf(gpFile, "Scaled Dz %f\n", scaledDz);
    
    switch(mVoxelCameraLookAlong)
    {
    case 0: // X

        mVoxelGridRes[0] = 128;

        // NOTE - modified frustum values to see the output
        
        left    = -scaledDz / 2.0f;
        right   =  scaledDz / 2.0f;
        bottom  = -scaledDy / 2.0f;
        top     =  scaledDy / 2.0f;
        zNear   =  1.0f;
        zFar    =  1.0f + scaledDx;

        // debug
        /*
        fprintf(gpFile, "Case 0:\n");
        fprintf(gpFile, "Left   %f\n", left);
        fprintf(gpFile, "Right  %f\n", right);
        fprintf(gpFile, "Bottom %f\n", bottom);
        fprintf(gpFile, "Top    %f\n", top);
        fprintf(gpFile, "zNear  %f\n", zNear);
        fprintf(gpFile, "zFar   %f\n", zFar);
        */
        
        setAngleY(-90);
        move(-centerZ, centerY, -(centerX + scaledDx / 2.0f + 1.0f));
        
        break;

    case 1: // Y
        
        mVoxelGridRes[1] = 128;

        left  = -scaledDx / 2.0f;
        right = scaledDx / 2.0f;
        bottom = -scaledDz / 2.0f;
        top    = scaledDz / 2.0f;
        zNear  = 1.0f;
        zFar   = 1.0f + scaledDy;

        // debug
        //fprintf(gpFile, "Case 1:\n");
        //fprintf(gpFile, "Left   %f\n", left);
        //fprintf(gpFile, "Right  %f\n", right);
        //fprintf(gpFile, "Bottom %f\n", bottom);
        //fprintf(gpFile, "Top    %f\n", top);
        //fprintf(gpFile, "zNear  %f\n", zNear);
        //fprintf(gpFile, "zFar   %f\n", zFar);

        setAngleX(90);
        move(centerX, -centerZ, -(centerY + scaledDy / 2.0f + 1.0f));

        break;

    case 2:     // Z 

        left  = -scaledDx / 2.0f;
        right = scaledDx / 2.0f;
        bottom = -scaledDy / 2.0f;
        top    = scaledDy / 2.0f;
        zNear  = 1.0f;
        zFar   = 1.0f + scaledDz;

        // debug
        //fprintf(gpFile, "Case 2:\n");
        //fprintf(gpFile, "Left   %f\n", left);
        //fprintf(gpFile, "Right  %f\n", right);
        //fprintf(gpFile, "Bottom %f\n", bottom);
        //fprintf(gpFile, "Top    %f\n", top);
        //fprintf(gpFile, "zNear  %f\n", zNear);
        //fprintf(gpFile, "zFar   %f\n", zFar);

        // no rotation necessary
        move(centerX, centerY, -(centerZ + scaledDz / 2.0f + 1.0f));

        break;
    }
    
    if (mVoxelGridRes[0] == 0)
        mVoxelGridRes[0] = mVoxelTextureResolution;
    if (mVoxelGridRes[1] == 0)
        mVoxelGridRes[1] = mVoxelTextureResolution;
    if (mVoxelGridRes[2] == 0)
        mVoxelGridRes[2] = mVoxelTextureResolution;

    // debug
    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Left   %f\n", left);
    fprintf(gpFile, "Right   %f\n", right);
    fprintf(gpFile, "Bottom %f\n", bottom);
    fprintf(gpFile, "Top     %f\n", top);
    fprintf(gpFile, "zNear   %f\n", zNear);
    fprintf(gpFile, "zFar    %f\n", zFar);
    fprintf(gpFile, "\n");*/

    setOrthographicFrustum(left, right, bottom, top, zNear, zFar);
   
    // debug
    //fprintf(gpFile, "Exitting ComputeVoxelTextureData()\n");
}

void coutVoxelTextureData(void)
{
    // debug
    //fprintf(gpFile,"Entering coutVoxelTextureData()");

    /*fprintf(gpFile, "\n");
    fprintf(gpFile, "Voxel Texture with mipmapping constraints\n");
    fprintf(gpFile, "Voxel Dimensions: %f\tx\t%f\tx\t%f\n", voxelCameraFrustum().width   / mVoxelTextureResolution,
                                                            voxelCameraFrustum().height  / mVoxelTextureResolution,              
                                                            voxelCameraFrustum().zRange / 128);

    fprintf(gpFile, "Voxelization camera looking along axis: %d\n", mVoxelCameraLookAlong);
    fprintf(gpFile, "Resolution: %d\tx\t%d\n", mVoxelTextureResolution, mVoxelTextureResolution);
    fprintf(gpFile, "Grid: %d\tx\t%d\tx\t%d\n", mVoxelGridRes[0], mVoxelGridRes[1], mVoxelGridRes[2]);
    fprintf(gpFile, "\n");*/

    //fprintf(gpFile,"Exitting coutVoxelTextureData()");
}


#endif
