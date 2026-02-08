#pragma once

//Project includes
#include "EMath.h"
#include "Texture.h"
#include "Vertex_Output.h"
#include "Mesh.h"

using namespace Elite;

/*
	Render-Triangle
	Should only be used in render-loop.
	Can be reused for all triangles of a mesh.
	Struct so the renderer can easy get & set variables without long function-names & function-calls.
	(not easy/clear in combination with the functions that set variables but it is supposed to be part of the renderer and so fully understood, no standalone struct)
*/
struct RTriangle
{
	void CalculateEdgesAndArea();
	void TransformPositions(const FMatrix4& transformation);
	void TransformNormals(const FMatrix3& normalTransformation);
	void DoPerspectiveDivide();
	bool IsInFrustum() const;
	bool IsCulled(Mesh::CullMode cullMode);
	void NDCToRaster(uint32_t width, uint32_t height);
	void StoreViewDirections(const FPoint3& cameraPostion);

	Vertex_Output vertices[3];
	FVector3 viewDirections[3];
	FVector2 edges[3];
	float doubledArea;

	const Texture* pDiffuseMap;
	const Texture* pNormalMap;
	const Texture* pSpecularMap;
	const Texture* pGlossinessMap;
	float shininess = 1.f;
};