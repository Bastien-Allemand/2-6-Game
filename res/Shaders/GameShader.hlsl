#include "PostProcessCommon.hlsli"

[numthreads(16, 16, 1)]
void CSMain(uint3 dispatchThreadID : SV_DispatchThreadID)
{
    float2 uv = dispatchThreadID.xy * gInvResolution;
    float4 color = gInput.Load(int3(dispatchThreadID.xy, 0));
    
    float saturation = gParams0.x;
    float gray = dot(color.rgb, float3(0.299, 0.587, 0.114));
    float4 grayColor = float4(gray, gray, gray, color.a);
    color = lerp(grayColor, color, saturation);
    
    float luminosity = gParams0.y;
    color = lerp(grayColor, color, luminosity);
    
    float contrast = gParams0.z;
    color.rgb = ((color.rgb - 0.5) * contrast) + 0.5;
    
    gOutput[dispatchThreadID.xy] = color;

}