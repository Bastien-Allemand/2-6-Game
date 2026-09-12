#define LightType_Directional 1
#define LightType_Point 2
#define LightType_Spot 3

struct Light
{
    float3 Strength;
    float FalloffStart;
    float3 Direction;
    float FalloffEnd;
    float3 Position;
    float SpotPower;
    uint Type;
    float3 Padding;
};

struct Material
{
    float4 DiffuseAlbedo;
    float3 FresnelR0;
    float Shininess;
};

float3 Normalize(float3 v)
{
    float len = length(v);
    return (len > 1e-4f) ? v / len : float3(0, 0, 0);
}

// Fonctions d'éclairage
float3 ComputeDirectionalLight(Light L, float3 normal)
{
    float3 lightDir = -Normalize(L.Direction);
    float lightIntensity = max(dot(normal, lightDir), 0.0f);
    return L.Strength * lightIntensity;
}

float3 ComputePointLight(Light L, float3 pos, float3 normal)
{
    float3 lightVec = L.Position - pos;
    float d = length(lightVec);

    if (d > L.FalloffEnd)
        return float3(0.0f, 0.0f, 0.0f);

    lightVec /= d;
    
    // Atténuation proportionnelle à la distance
    float att = saturate((L.FalloffEnd - d) / max(L.FalloffEnd - L.FalloffStart, 1e-4f));
    float diffuse = max(dot(normal, lightVec), 0.0f);
    
    return L.Strength * diffuse * att;
}

float3 ComputeSpotLight(Light L, float3 pos, float3 normal)
{
    float3 lightVec = L.Position - pos;
    float d = length(lightVec);

    if (d > L.FalloffEnd || d < 1e-4f)
        return float3(0.0f, 0.0f, 0.0f);

    lightVec /= d;
    float3 spotDir = Normalize(L.Direction);

    float att = saturate((L.FalloffEnd - d) / max(L.FalloffEnd - L.FalloffStart, 1e-4f));
    //float diffuse = max(dot(normal, lightVec), 0.0f);
    
    const float innerCos = cos(radians(12.0f));
    const float outerCos = cos(radians(24.0f));

    float cosTheta = dot(-lightVec, spotDir);
    float cone = smoothstep(outerCos, innerCos, cosTheta);
    cone *= pow(saturate(cosTheta), max(L.SpotPower, 1.0f));

    return L.Strength * att * cone;
}

float3 ComputeLight(Light L, float3 pos, float3 normal)
{
    if (L.Type == LightType_Directional)
        return ComputeDirectionalLight(L, normal);
    else if (L.Type == LightType_Point)
        return ComputePointLight(L, pos, normal);
    else if (L.Type == LightType_Spot)
        return ComputeSpotLight(L, pos, normal);
        
    return float3(0.0f, 0.0f, 0.0f);
}