#version 330 core

uniform float screenHeight;

uniform vec2 rectPos;
uniform vec2 rectSize;

uniform vec4 cornerRadius;

uniform vec4 shadowColor;

uniform float shadowBlur;
uniform float shadowOffsetX;
uniform float shadowOffsetY;
uniform float shadowSpread;

out vec4 FragColor;


float roundedBoxSDF(vec2 p, vec2 b, vec4 r)
{
	float radius;

	if (p.x < 0.0)
	{
		radius = (p.y < 0.0) ? r.x : r.w;
	}
	else
	{
		radius = (p.y < 0.0) ? r.y : r.z;
	}

	vec2 q = abs(p) - b + vec2(radius);

	return length(max(q, 0.0))
		+ min(max(q.x, q.y), 0.0)
		- radius;
}


void main()
{
	vec2 fragPos = vec2(
		gl_FragCoord.x,
		screenHeight - gl_FragCoord.y
	);

	vec2 halfSize = rectSize * 0.5;

	vec2 center = rectPos + halfSize;

	center += vec2(
		shadowOffsetX,
		shadowOffsetY
	);

	vec2 p = fragPos - center;

	vec4 radius = min(
		cornerRadius + vec4(shadowSpread),
		vec4(halfSize.x + shadowSpread)
	);

	radius = min(
		radius,
		vec4(halfSize.y + shadowSpread)
	);

	float dist = roundedBoxSDF(
		p,
		halfSize + vec2(shadowSpread),
		radius
	);

	float blur = max(shadowBlur, 0.001);

	float alpha = 1.0 - smoothstep(
		-blur,
		blur,
		dist
	);

	FragColor = vec4(
		shadowColor.rgb,
		shadowColor.a * alpha
	);
}
