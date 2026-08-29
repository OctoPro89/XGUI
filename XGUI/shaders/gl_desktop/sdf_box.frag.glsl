#version 330 core

uniform float screenHeight;

uniform vec2 rectPos;
uniform vec2 rectSize;

// x = top-left
// y = top-right
// z = bottom-right
// w = bottom-left
uniform vec4 cornerRadius;

uniform vec4 color;

uniform bool gradientEnabled;
uniform vec4 gradientTop;
uniform vec4 gradientBottom;

uniform bool borderEnabled;

// x = top
// y = right
// z = bottom
// w = left
uniform vec4 borderWidth;
uniform vec4 borderColor;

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

	return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - radius;
}


vec4 clampCornerRadius(vec4 radius, vec2 halfSize)
{
	radius = max(radius, vec4(0.0));

	radius = min(
		radius,
		vec4(halfSize.x)
	);

	radius = min(
		radius,
		vec4(halfSize.y)
	);

	return radius;
}


void main()
{
	vec2 fragPos = vec2(
		gl_FragCoord.x,
		screenHeight - gl_FragCoord.y
	);

	vec2 halfSize = rectSize * 0.5;
	vec2 center = rectPos + halfSize;

	vec2 p = fragPos - center;

	// --------------------------------------------------
	// Outer rounded rectangle
	// --------------------------------------------------

	vec4 outerRadius = clampCornerRadius(
		cornerRadius,
		halfSize
	);

	float outerDist = roundedBoxSDF(
		p,
		halfSize,
		outerRadius
	);

	float aa = max(fwidth(outerDist), 0.5);

	float fillAlpha = 1.0 - smoothstep(
		0.0,
		aa,
		outerDist
	);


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

	if (borderEnabled)
	{
		vec4 widths = max(
			borderWidth,
			vec4(0.0)
		);

		float maxHorizontal = min(
			halfSize.x,
			min(widths.y, widths.w)
		);

		float maxVertical = min(
			halfSize.y,
			min(widths.x, widths.z)
		);

		// Inset the inner rectangle independently on
		// each side.
		vec2 innerHalfSize = halfSize - vec2(
			(widths.w + widths.y) * 0.5,
			(widths.x + widths.z) * 0.5
		);

		innerHalfSize = max(
			innerHalfSize,
			vec2(0.001)
		);

		// Shift the inner rectangle so asymmetric borders
		// remain aligned with the corresponding outer edges.
		vec2 innerCenterOffset = vec2(
			(widths.w - widths.y) * 0.5,
			(widths.x - widths.z) * 0.5
		);

		vec2 innerP = p - innerCenterOffset;

		// Each inner corner is reduced by the two border
		// widths touching that corner.
		vec4 innerRadius = vec4(
			max(outerRadius.x - max(widths.x, widths.w), 0.0),
			max(outerRadius.y - max(widths.x, widths.y), 0.0),
			max(outerRadius.z - max(widths.z, widths.y), 0.0),
			max(outerRadius.w - max(widths.z, widths.w), 0.0)
		);

		innerRadius = clampCornerRadius(
			innerRadius,
			innerHalfSize
		);

		float innerDist = roundedBoxSDF(
			innerP,
			innerHalfSize,
			innerRadius
		);

		float innerAlpha = 1.0 - smoothstep(
			0.0,
			aa,
			innerDist
		);

		float borderAlpha = clamp(
			fillAlpha - innerAlpha,
			0.0,
			1.0
		);

		finalColor = mix(
			borderColor,
			fillColor,
			innerAlpha
		);

		finalColor.a = max(
			borderAlpha * borderColor.a,
			innerAlpha * fillColor.a
		);
	}


	finalColor.a *= fillAlpha;

	FragColor = finalColor;
}
