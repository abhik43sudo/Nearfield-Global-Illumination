#version 450 core

in vec3 P_world;
in vec3 N_world;
in vec3 T_world;

in vec2 out_texcoord;

in vec4 out_color;

in vec3 P;
in vec3 N;

uniform sampler2D diffuseTexture;   // slot 0
uniform sampler2D colorTexture;     // slot 1
uniform sampler2D normalMapTexture; // slot 2

uniform vec3 I;                     // Luminosity (german Lichtstaerke [candela])

uniform float spotCosCutoff;        // cosinus of (outer) cutoff angle
uniform float spotInnerCosCutoff;   // cosinus of (inner) cutoff angle
uniform float spotExponent;
uniform float constantAttenuation;
uniform float quadraticAttenuation;

layout (location = 0) out vec4 luminance;
layout (location = 1) out vec4 position;
layout (location = 2) out vec4 normal;
layout (location = 3) out vec4 material;

uniform mat4 inverseViewMatrix;

vec4 diffuseMaterial = vec4(1.0, 1.0, 1.0, 1.0);
float shininess      = 128.0;

void main(void)
{
    position = vec4(P_world, abs(P.z));
    
    vec3 n      = normalize(N_world);
    vec3 t      = normalize(T_world);
    vec3 b      = cross(n, t);
    mat3 TBN    = mat3(t, b, n);

    vec3 nm     = texture(normalMapTexture, out_texcoord).xyz * 2.0 - vec3(1.0);
    nm          = TBN * normalize(nm);

    normal      = vec4(normalize(nm), 0);
    //normal    = vec4(normalize(N_world), 0);

    luminance = vec4(0);

    vec4 color = texture(colorTexture, out_texcoord);

    material.rgb = color.rgb * color.a // out_color * materialSenderScaleFactor
        / 3.14159265359
        * pow(texture(diffuseTexture, out_texcoord.st). rgb, vec3(2.2));
    
    material.a = shininess;

    float att = 0.0;
    // lightPos: (0, 0, 0) = camera = light
    float lightDistance = length(P);
    vec3 lightVec = -P/lightDistance; // normalize

    //(0, 0, -1) : standard camera viewing direction
    vec3 spotDirection = vec3(0, 0, -1);

    float spotEffect = lightVec.z; // = dot(spotDirection, -lightVec);

    if (spotEffect >= spotCosCutoff)
    {
        //float falloff = 1.0;
        float falloff = clamp((spotEffect-spotInnerCosCutoff) / 
            (spotInnerCosCutoff - spotCosCutoff), 0.0, 1.0);

        att = falloff * pow(spotEffect, spotExponent) / (constantAttenuation +
            quadraticAttenuation * lightDistance * lightDistance);
        // else: this point lies outside the cone of illumination produced by the spotlight.


        luminance.rgb = I * max(0.0, dot(normalize(N), lightVec)) * att * material.rgb;


        material.rgb = material.rgb * pow(spotEffect, spotExponent);

    }
    else
    {
        luminance *= 0.0;
        material  *= 0.0;
    }
}
