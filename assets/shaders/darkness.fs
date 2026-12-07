#version 330

uniform vec2 lightPosition;
uniform float lightRadius;

out vec4 finalColor;

void main()
{
    float distanceToLight = distance(gl_FragCoord.xy, lightPosition);
    // smoothstep keeps the center clear then gently fades darkness in near the light edge
    float darkness = smoothstep(
        lightRadius * 0.72,
        lightRadius,
        distanceToLight
    ) * 0.97;

    finalColor = vec4(0.0, 0.0, 0.0, darkness);
}
