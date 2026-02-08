#include "pch.h"
#include "RTriangle.h"

void RTriangle::CalculateEdgesAndArea()
{
	const FPoint2& p0 = reinterpret_cast<const FPoint2&>(vertices[0].position);
	const FPoint2& p1 = reinterpret_cast<const FPoint2&>(vertices[1].position);
	const FPoint2& p2 = reinterpret_cast<const FPoint2&>(vertices[2].position);

	edges[0] = p1 - p0;
	edges[1] = p2 - p1;
	edges[2] = p0 - p2;
	doubledArea = Cross(edges[0], -edges[2]);
}

void RTriangle::TransformPositions(const FMatrix4& transformation)
{
	vertices[0].position = transformation * vertices[0].position;
	vertices[1].position = transformation * vertices[1].position;
	vertices[2].position = transformation * vertices[2].position;
}

void RTriangle::TransformNormals(const FMatrix3& normalTransformation)
{
	vertices[0].normal = normalTransformation * vertices[0].normal;
	vertices[1].normal = normalTransformation * vertices[1].normal;
	vertices[2].normal = normalTransformation * vertices[2].normal;

	vertices[0].tangent = normalTransformation * vertices[0].tangent;
	vertices[1].tangent = normalTransformation * vertices[1].tangent;
	vertices[2].tangent = normalTransformation * vertices[2].tangent;
}

void RTriangle::DoPerspectiveDivide()
{
	for (int i = 0; i < 3; ++i)
	{
		FPoint4& point = vertices[i].position;
		point.x /= point.w;
		point.y /= point.w;
		point.z /= point.w;
	}
}

bool RTriangle::IsInFrustum() const
{
	for (int i = 0; i < 3; ++i)
	{
		const FPoint4& point = vertices[i].position;

		if (point.x < -1.f || point.x > 1.f
			|| point.y < -1.f || point.y > 1.f
			|| point.z < 0.f || point.z > 1.f)
			return false;
	}
	return true;
}

bool RTriangle::IsCulled(Mesh::CullMode cullMode)
{
	if (cullMode == Mesh::CullMode::None)
		return false;

	const FVector3 edge01 = reinterpret_cast<const FPoint3&>(vertices[1].position) - reinterpret_cast<const FPoint3&>(vertices[0].position);
	const FVector3 edge02 = reinterpret_cast<const FPoint3&>(vertices[2].position) - reinterpret_cast<const FPoint3&>(vertices[0].position);
	const FVector3 triangleNormal = Cross(edge01, edge02);

	if (cullMode == Mesh::CullMode::Front)
		return triangleNormal.z > 0.f;
	else
		return triangleNormal.z < 0.f;
}

void RTriangle::NDCToRaster(uint32_t width, uint32_t height)
{
	for (int i = 0; i < 3; ++i)
	{
		FPoint4& point = vertices[i].position;

		point.x = (point.x + 1.f) / 2.f * width;
		point.y = (1.f - point.y) / 2.f * height;
	}
}

void RTriangle::StoreViewDirections(const FPoint3& cameraPosition)
{
	viewDirections[0] = GetNormalized(reinterpret_cast<const FPoint3&>(vertices[0].position) - cameraPosition);
	viewDirections[1] = GetNormalized(reinterpret_cast<const FPoint3&>(vertices[1].position) - cameraPosition);
	viewDirections[2] = GetNormalized(reinterpret_cast<const FPoint3&>(vertices[2].position) - cameraPosition);
}