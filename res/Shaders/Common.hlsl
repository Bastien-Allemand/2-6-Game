#include "lighting.hlsl"

cbuffer cbPerObject : register(b0)
{
    float4x4 gworld;
    float4x4 gworldInvTrans;
    float4 gUvRect;
    float4 gColor;
};

Texture2D gDiffuseMap : register(t0);
SamplerState gSamLinear : register(s0);

cbuffer cbPass : register(b1)
{
    float4x4 gviewProj;
    float3 gEyePosW;
    float cbPassPad;

    float4 gAmbientLight;
    uint gLightCount;
    float3 cbPassPad2;
    
    float4x4 gDirLightViewProj;
    float4x4 gSpotLightViewProj;

    float4 gPointLightPosRange;
    float gShadowBiasDir;
    float gShadowBiasSpot;
    float gShadowBiasPoint;
    float gShadowStrength;
};

StructuredBuffer<Light> gLights : register(t1);

Texture2D<float> gDirShadowMap : register(t2);
Texture2D<float> gSpotShadowMap : register(t3);
TextureCube<float> gPointShadowMap : register(t4);

SamplerComparisonState gSamShadowCmp : register(s1);
SamplerState gSamShadowLinear : register(s2);