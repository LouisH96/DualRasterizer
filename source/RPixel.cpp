#include "pch.h"
#include "RPixel.h"

RPixel::RPixel(const RTriangle& triangle)
	: triangle{ triangle }
	, p0{ triangle.vertices[0].position }
	, p1{ triangle.vertices[1].position }
	, p2{ triangle.vertices[2].position }
	, weights{}
	, position{}
	, zDepth{}, wDepth{}
	, normal{}, tangent{}, viewDirection{}
	, uv{}
{
}

bool RPixel::DoInsideOutTest()
{
	//-compare pixel to v0->v1
	FVector2 toPixel = position - reinterpret_cast<const FPoint2&>(p0);
	weights[2] = Cross(triangle.edges[0], toPixel) / triangle.doubledArea;
	if (weights[2] < 0.f)
		return false;

	//-compare pixel to v2->v0
	weights[1] = Cross(triangle.edges[2], toPixel) / triangle.doubledArea;
	if (weights[1] < 0.f)
		return false;

	//-compare pixel to v1->v2
	toPixel = position - reinterpret_cast<const FPoint2&>(p1);
	weights[0] = Cross(triangle.edges[1], toPixel) / triangle.doubledArea;
	if (weights[0] < 0.f)
		return false;

	return true;
}

void RPixel::InterpolateDepths()
{
	zDepth = 1.f / (weights[0] / p0.z
		+ weights[1] / p1.z
		+ weights[2] / p2.z);

	wDepth = 1.f / (weights[0] / p0.w
		+ weights[1] / p1.w
		+ weights[2] / p2.w);
}

void RPixel::InterpolateAttributes()
{
	const Vertex_Output& v0 = triangle.vertices[0];
	const Vertex_Output& v1 = triangle.vertices[1];
	const Vertex_Output& v2 = triangle.vertices[2];

	const float multiplier[3]
	{
		weights[0] / p0.w,
		weights[1] / p1.w,
		weights[2] / p2.w
	};

	//--- UV ---
	uv = wDepth * (
		reinterpret_cast<const FVector2&>(v0.uv) * multiplier[0]
		+ reinterpret_cast<const FVector2&>(v1.uv) * multiplier[1]
		+ reinterpret_cast<const FVector2&>(v2.uv) * multiplier[2]);

	//--- Normal ---
	normal = wDepth * (
		v0.normal * multiplier[0]
		+ v1.normal * multiplier[1]
		+ v2.normal * multiplier[2]);
	Normalize(normal);

	//--- Tangent ---
	tangent = wDepth * (
		v0.tangent * multiplier[0]
		+ v1.tangent * multiplier[1]
		+ v2.tangent * multiplier[2]);
	Normalize(tangent);

	//--- Viewdirection ---
	viewDirection = wDepth * (
		triangle.viewDirections[0] * multiplier[0]
		+ triangle.viewDirections[1] * multiplier[1]
		+ triangle.viewDirections[2] * multiplier[2]);
	Normalize(viewDirection);

	//--- Diffuse Color ---
	color = (v0.color * multiplier[0]
		+ v1.color * multiplier[1]
		+ v2.color * multiplier[2]) * wDepth;
}