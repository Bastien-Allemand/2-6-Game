#include "Common.hlsl"

struct VertexIn
{
    float3 v : POSITION;
    float3 vN : NORMAL;
    float2 vT : TEXCOORD;
    float4 color : COLOR;
};

struct VertexOut
{
    float4 posH : SV_POSITION;
};

VertexOut VS(VertexIn vIn)
{
    VertexOut vOut = (VertexOut) 0.0f;
    float4 worldPos = mul(float4(vIn.v, 1.0f), gworld);
    vOut.posH = mul(worldPos, gDirLightViewProj);
    return vOut;
}