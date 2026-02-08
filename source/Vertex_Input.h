#pragma once

//Project includes
#include "EMath.h"
#include "ERGBColor.h"

struct Vertex_Input
{
	Vertex_Input(Elite::FPoint3 position, Elite::FPoint2 uv, Elite::FVector3 normal = { 0.f,0.f,1.f }, Elite::RGBColor color = { 1.f,1.f,1.f })
		: position{ position }, color{ color }, uv{ uv }, normal{ normal }, tangent{0.f,0.f,1.f}{};

	Vertex_Input(Elite::FPoint3 position, Elite::RGBColor color, Elite::FPoint2 uv = { 0.f,0.f })
		: position{ position }, color{ color }, uv{ uv }, normal{0.f,0.f,1.0f}, tangent{0.f,0.f,1.f}{};

	Elite::FPoint3 position;
	Elite::RGBColor color;
	Elite::FPoint2 uv;
	Elite::FVector3 normal;
	Elite::FVector3 tangent;
};