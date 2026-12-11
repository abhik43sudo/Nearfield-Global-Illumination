#version 450 core

#define PI 3.14159265359

in vec2 out_texcoord;

uniform sampler2D directLightBuffer;
uniform sampler2D indirectLightBuffer;
uniform sampler2D materialBuffer;
uniform sampler2D positionBuffer;

uniform float scaleIL;
uniform float scaleLdir;

uniform bool addDirectLight;


out vec3 result;

void main()
{
   vec4 material = texture2D(materialBuffer, out_texcoord.st);
   vec3 L_dir = texture2D(directLightBuffer, out_texcoord.st).rgb;
   if(material.z < 100.0)
   {
      vec3 indir = texture(indirectLightBuffer, out_texcoord.st).rgb;

      // assume all pixels have diffuse material

      // L_indir = E_indir * brdf_diffuse
      result = scaleIL * indir * material.rgb;


      if(addDirectLight)
         result += scaleLdir * L_dir;
      //gl_FragColor.a = 1.0;

      result = max(vec3(0.00001), result);

   }
   else
   {
      result = L_dir;
   }

}