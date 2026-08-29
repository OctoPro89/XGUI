/*
#version 330 core

uniform float screenHeight;
uniform float cornerRadius;
uniform vec4 color;
uniform vec2 rectPos;
uniform vec2 rectSize;

out vec4 FragColor;

float roundedBoxSDF(vec2 p, vec2 b, float r) {
    return length(max(abs(p) - b + r, 0.0)) - r;
}

void main() {
    vec2 fragPos = vec2(gl_FragCoord.x, screenHeight - gl_FragCoord.y);

    vec2 halfSize = rectSize * 0.5;
    vec2 center = rectPos + halfSize;            // Center of rectangle

    float edgeSoftness = 0.5;

    vec2 p = fragPos - center;

    float dist = roundedBoxSDF(p, halfSize, cornerRadius);
    float alpha = 1.0 - smoothstep(0.0, edgeSoftness, dist);

    FragColor = vec4(color.rgb, alpha * color.a);
}
*/

#version 330 core

uniform float screenHeight;

uniform vec2 rectPos;
uniform vec2 rectSize;

uniform float cornerRadius;

uniform vec4 color;

uniform bool gradientEnabled;
uniform vec4 gradientTop;
uniform vec4 gradientBottom;

uniform bool borderEnabled;
uniform float borderWidth;
uniform vec4 borderColor;

out vec4 FragColor;


float roundedBoxSDF(vec2 p, vec2 b, float r)
{
    vec2 q = abs(p) - b + r;
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}


void main()
{
    // Convert OpenGL's bottom-left coordinate system
    // into XGUI's top-left coordinate system.
    vec2 fragPos = vec2(
        gl_FragCoord.x,
        screenHeight - gl_FragCoord.y
    );

    vec2 halfSize = rectSize * 0.5;
    vec2 center = rectPos + halfSize;

    vec2 p = fragPos - center;

    float radius = min(
        cornerRadius,
        min(halfSize.x, halfSize.y)
    );

    float dist = roundedBoxSDF(
        p,
        halfSize,
        radius
    );

    // Screen-space antialiasing.
    float aa = max(fwidth(dist), 0.5);

    // Inside of the rounded rectangle.
    float fillAlpha =
        1.0 - smoothstep(0.0, aa, dist);


    // --------------------------------------------------
    // Fill
    // --------------------------------------------------

    vec4 fillColor = color;

    if (gradientEnabled)
    {
        float t = clamp(
            (fragPos.y - rectPos.y) / rectSize.y,
            0.0,
            1.0
        );

        fillColor = mix(
            gradientTop,
            gradientBottom,
            t
        );
    }


    // --------------------------------------------------
    // Border
    // --------------------------------------------------

    vec4 finalColor = fillColor;

    if (borderEnabled && borderWidth > 0.0)
    {
        // Distance from the inner edge of the border.
        float innerDist = dist + borderWidth;

        float innerAlpha =
            1.0 - smoothstep(
                0.0,
                aa,
                innerDist
            );

        // Border occupies the region between
        // the outside and inside edges.
        float borderAlpha =
            clamp(
                fillAlpha - innerAlpha,
                0.0,
                1.0
            );

        finalColor = mix(
            borderColor,
            fillColor,
            innerAlpha
        );

        finalColor.a =
            max(
                borderAlpha * borderColor.a,
                innerAlpha * fillColor.a
            );
    }


    finalColor.a *= fillAlpha;

    FragColor = finalColor;
}
