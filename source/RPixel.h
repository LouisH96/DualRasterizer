#pragma once

//Project includes
#include "EMath.h"
#include "ERGBColor.h"
#include "RTriangle.h"

/*
	Render-Pixel / Output_Vertex
	Should only be used in render-loop.
	Can be reused for all pixel 'related' to a RTriangle.
	Struct so the renderer/shader can easy get & set variables without long function-names & function-calls.
	(not easy/clear in combination with the functions that set variables(not completly sometimes) but it is supposed to be part of the renderer and so fully understood, no standalone struct)
*/
struct RPixel
{
	RPixel(const RTriangle& triangle);
	bool DoInsideOutTest(); //does inside-out-test and sets weights (not all weights are set if the test fails)
	void InterpolateDepths();
	void InterpolateAttributes();

	const RTriangle& triangle;
	const FPoint4& p0; //triangle point/position-reference (for shorter code)
	const FPoint4& p1;
	const FPoint4& p2;

	float weights[3];

	Elite::FPoint2 position;
	float zDepth;
	float wDepth;
	Elite::FVector3 viewDirection;

	Elite::RGBColor color;
	Elite::FVector2 uv;
	Elite::FVector3 normal;
	Elite::FVector3 tangent;
};