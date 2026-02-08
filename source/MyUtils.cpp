#include "pch.h"
#include "MyUtils.h"

//STD includes
#include <iostream>

//Using namespaces
using namespace std;
using namespace Elite;

void MyUtils::GetBounds(const Vertex_Output vertices[3], Elite::FPoint2& min, Elite::FPoint2& max)
{
	//for shorter names
	const FPoint4& v0 = vertices[0].position;
	const FPoint4& v1 = vertices[1].position;
	const FPoint4& v2 = vertices[2].position;

	//set init values to v0
	min = max = reinterpret_cast<const FPoint2&>(vertices[0].position);

	//override min or max by v1
	//-x
	if (v1.x < min.x)
		min.x = v1.x;
	else
		max.x = v1.x;
	//-y
	if (v1.y < min.y)
		min.y = v1.y;
	else
		max.y = v1.y;

	//check v2
	//-x
	if (v2.x < min.x)
		min.x = v2.x;
	else if (v2.x > max.x)
		max.x = v2.x;
	//-y
	if (v2.y < min.y)
		min.y = v2.y;
	else if (v2.y > max.y)
		max.y = v2.y;
}

FMatrix4 MyUtils::MakeTransformation(const FPoint3& position, const FVector3& zAxis)
{
	const FVector3 xAxis{ GetNormalized(Cross({0.f,1.f,0.f}, zAxis)) };
	const FVector3 yAxis{ GetNormalized(Cross(zAxis, xAxis)) };

	return FMatrix4{
		FVector4(xAxis),
		FVector4(yAxis),
		FVector4(zAxis),
		FVector4(position)
	};
}

void MyUtils::RecalculateRotation(FMatrix4& transformMation, const FVector3& zAxis)
{
	const FVector3 xAxis{ GetNormalized(Cross({0.f,1.f,0.f}, zAxis)) };
	const FVector3 yAxis{ GetNormalized(Cross(zAxis, xAxis)) };

	transformMation[0] = xAxis;
	transformMation[1] = yAxis;
	transformMation[2] = zAxis;
}

FMatrix4 MyUtils::ChangeCoordSystem(const FMatrix4& onb)
{
	FMatrix4 m {onb};
	m[0].z = -m[0].z;
	m[1].z = -m[1].z;
	m[3].z = -m[3].z;

	m[2].x = -m[2].x;
	m[2].y = -m[2].y;
	return m;
}

void MyUtils::PrintFeatureState(std::string description, bool state)
{
	std::cout << description << ": ";
	if (state)
		std::cout << "on\n";
	else
		std::cout << "off\n";
}
