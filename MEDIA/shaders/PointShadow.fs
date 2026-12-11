#version 450 core

in vec2 out_texcoord;

uniform mat4    shadowViewProjMatrices[4];
uniform vec3    lightPos;
uniform float   radius;
uniform vec2    invShadowMapSize;

uniform sampler2D positionBuffer; // world space
layout (binding = 1) uniform sampler2DShadow shadowMap;

out vec3 shadowValue;


#define NUM_SAMPLES 16

const vec2 filterKernel[NUM_SAMPLES] =
{
  vec2(-0.94201624, -0.39906216),
  vec2(0.94558609, -0.76890725),
  vec2(-0.094184101, -0.92938870),
  vec2(0.34495938, 0.29387760),
  vec2(-0.91588581, 0.45771432),
  vec2(-0.81544232, -0.87912464),
  vec2(-0.38277543, 0.27676845),
  vec2(0.97484398, 0.75648379),
  vec2(0.44323325, -0.97511554),
  vec2(0.53742981, -0.47373420),
  vec2(-0.26496911, -0.41893023),
  vec2(0.79197514, 0.19090188),
  vec2(-0.24188840, 0.99706507),
  vec2(-0.81409955, 0.91437590),
  vec2(0.19984126, 0.78641367),
  vec2(0.14383161, -0.14100790)
};



#define FILTER_RADIUS 1.5

const vec3 faceVectors[4] =
{
  vec3(0.0, -0.57735026, 0.81649661),
  vec3(0.0, -0.57735026, -0.81649661),
  vec3(-0.81649661, 0.57735026, 0.0),
  vec3(0.81649661, 0.57735026, 0.0)
};

uint GetFaceIndex(in vec3 dir)
{
  mat4x3 faceMatrix;
  faceMatrix[0] = faceVectors[0];
  faceMatrix[1] = faceVectors[1];
  faceMatrix[2] = faceVectors[2];
  faceMatrix[3] = faceVectors[3]; 
  vec4 dotProducts = dir*faceMatrix;
  float maximum = max (max(dotProducts.x, dotProducts.y), max(dotProducts.z, dotProducts.w));
  uint index;
  if(maximum == dotProducts.x)
    index = 0;
  else if(maximum == dotProducts.y)
    index = 1;
  else if(maximum == dotProducts.z)
    index = 2;
  else 
    index = 3;
  return index;
}

void main()
{
  vec3 P = texture2D(positionBuffer, out_texcoord.st).xyz;

  if (P.z < 100.0)
  {
    // vector from this position to the lightsource
    vec3 lightVec = lightPos - P;
    float lightDistance = length(lightVec);
    lightVec /= lightDistance;

    float lightRadius = radius;

    // shadow term
    uint faceIndex   = GetFaceIndex(-lightVec);
    vec4 result      = shadowViewProjMatrices[faceIndex]*vec4(P, 1.0);
    result.xyz      /= result.w;
    result.xyz       = (result.xyz*0.5)+0.5;
    float shadowTerm = 0.0;
    const vec2 filterRadius = invShadowMapSize.xy*FILTER_RADIUS; 
    for(uint i=0; i<NUM_SAMPLES; i++)
    {
      vec3 texCoords;
      texCoords.xy = result.xy+(filterKernel[i]*filterRadius);
      texCoords.z = result.z;
      shadowTerm += texture(shadowMap, texCoords);
    }
    shadowTerm /= NUM_SAMPLES;

    shadowValue = vec3(shadowTerm);
  }
  else
  {
    shadowValue = vec3(1.0);
  }
}
