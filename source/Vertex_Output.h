#pragma once

//Project includes
#include "EMath.h"
#include "ERGBColor.h"
#include "Vertex_Input.h"

struct Vertex_Output
{
	Vertex_Output()
		: position{}
		, color{}
		, uv{}
		, normal{}
		, tangent{}
	{}

	Vertex_Output(const Vertex_Input& input)
		: position{input.position}
		, color{input.color}
		, uv{input.uv}
		, normal{input.normal}
		, tangent{input.tangent}
	{}

	Elite::FPoint4 position;
	Elite::RGBColor color;
	Elite::FPoint2 uv;
	Elite::FVector3 normal;
	Elite::FVector3 tangent;
};