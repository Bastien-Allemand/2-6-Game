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
    float3 vW : POSITION;
    float3 vN : NORMAL;
    float2 vT : TEXCOORD;
    float4 color : COLOR;
    float4 posDirLightH : TEXCOORD1;
    float4 posSpotLightH : TEXCOORD2;
};

VertexOut VS(VertexIn vIn)
{
    VertexOut vOut = (VertexOut) 0.0f;
    
    float4 worldPos = mul(float4(vIn.v, 1.0f), gworld);
    vOut.posH = mul(worldPos, gviewProj);
    vOut.vW = worldPos.xyz;
    vOut.vN = mul(vIn.vN, (float3x3) gworldInvTrans);

    vOut.vT = gUvRect.xy + vIn.vT * gUvRect.zw;
    vOut.color = vIn.color;

    vOut.posDirLightH = mul(worldPos, gDirLightViewProj);
    vOut.posSpotLightH = mul(worldPos, gSpotLightViewProj);
    
    return vOut;
}

float SampleShadow2D(Texture2D<float> map, float4 lightPosH, float bias)
{
    float3 proj = lightPosH.xyz / max(lightPosH.w, 1e-6f);
    float2 uv = float2(proj.x * 0.5f + 0.5f, -proj.y * 0.5f + 0.5f);
    if (uv.x < 0 || uv.x > 1 || uv.y < 0 || uv.y > 1)
        return 1.0f;
    return map.SampleCmpLevelZero(gSamShadowCmp, uv, proj.z - bias);
}

float SampleShadowCube(float3 worldPos, float3 lightPos, float lightRange, float bias)
{
    float3 L = worldPos - lightPos;
    float dist = length(L);
    if (dist >= lightRange || dist <= 1e-5f)
        return 1.0f;

    float3 dir = L / dist;
    
    float mapDepth = gPointShadowMap.SampleLevel(gSamShadowLinear, dir, 0).r;
    float currentDepth = dist / lightRange;

    return (currentDepth - bias <= mapDepth) ? 1.0f : 0.0f;
}

float4 PS(VertexOut pIn) : SV_Target
{    
    float4 texColor = gDiffuseMap.Sample(gSamLinear, pIn.vT);
    float4 baseColor = texColor * pIn.color * gColor;

    float3 N = normalize(pIn.vN);

    float dirShadow = SampleShadow2D(gDirShadowMap, pIn.posDirLightH, gShadowBiasDir);
    float spotShadow = SampleShadow2D(gSpotShadowMap, pIn.posSpotLightH, gShadowBiasSpot);
    float pointShadow = SampleShadowCube(pIn.vW, gPointLightPosRange.xyz, gPointLightPosRange.w, gShadowBiasPoint);
    
    float3 totalLight = gAmbientLight.rgb;

    [loop]
    for (uint i = 0; i < gLightCount; ++i)
    {
        float3 l = ComputeLight(gLights[i], pIn.vW, N);
        float s = 1.0f;

        if (gLights[i].Type == LightType_Directional)
            s = dirShadow;
        else if (gLights[i].Type == LightType_Spot)
            s = spotShadow;
        else if (gLights[i].Type == LightType_Point)
            s = pointShadow;

        l *= lerp(1.0f - gShadowStrength, 1.0f, s);
        totalLight += l;
    }

    float4 finalColor = float4(totalLight, 1.0f) * baseColor;
    finalColor.a = baseColor.a;

    return finalColor;
}