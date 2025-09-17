#version 460 core
in vec3 vWorldPos;
out vec4 FragColor;

uniform vec3  cameraPos;

uniform vec3  BaseColor      = vec3(0.12);
uniform vec3  MinorLineColor = vec3(0.25);
uniform vec3  MajorLineColor = vec3(0.25,0.25,0.25);
uniform float MinorStep    = 1.0;
uniform float MajorEvery   = 10.0;
uniform float ThicknessPx  = 1.25;

uniform float FadeStart    = 50.0;
uniform float FadeEnd      = 180.0;

// Anti Aliasing
float lineMask1D(float coord, float thicknessPx)
{
    float x   = fract(coord);
    float distToEdge = min(x, 1.0 - x);
    float w = fwidth(coord);
    float halfWidth = 0.5 * thicknessPx * w;
    return 1.0 - smoothstep(0.0, halfWidth, distToEdge);
}

void main()
{
    vec2 p = vWorldPos.xz;

    vec2 minorUV = p / MinorStep;
    float minorX = lineMask1D(minorUV.x, ThicknessPx);
    float minorY = lineMask1D(minorUV.y, ThicknessPx);
    float minorLine = max(minorX, minorY);

    vec2 majorUV = minorUV / MajorEvery;
    float majorX = lineMask1D(majorUV.x, ThicknessPx * 1.25);
    float majorY = lineMask1D(majorUV.y, ThicknessPx * 1.25);
    float majorLine = max(majorX, majorY);

    float minorOnly = clamp(minorLine * (1.0 - majorLine), 0.0, 1.0);
    float majorOnly = clamp(majorLine, 0.0, 1.0);

    vec3 col = BaseColor;
    col = mix(col, MinorLineColor, minorOnly);
    col = mix(col, MajorLineColor, majorOnly);
	float d = distance(vWorldPos, cameraPos);

	float farAmount = smoothstep(FadeStart, FadeEnd, d);

	float gridVis = 1.0 - farAmount;

    float lineMask = max(minorOnly, majorOnly);
	col = mix(BaseColor, col, gridVis);
    FragColor = vec4(col, lineMask*gridVis);
}
