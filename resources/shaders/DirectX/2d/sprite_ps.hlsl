#include <globalParameters.hlsli>
#include <objectParameters.hlsli>
#include <common.hlsli>
#include <2d.hlsli>

cbuffer pixelConstants: register(b1) {
    float3 tint = float3(1, 1, 1);
    float alpha = 1.0f;
    float2 flip = float2(1, 1);
}

SamplerState pointSampler: register(s0);
Texture2D colorTexture: register(t0);

float4 pixelMain(DefaultPixel2D input): SV_Target {
    float4 color = colorTexture.Sample(pointSampler, (input.texCoord * flip) % 1);
    return float4(color.rgb * tint, color.a * alpha);
}
