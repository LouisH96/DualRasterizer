#pragma once

//STD includes
#include <vector>
#include <string>

//Project includes
#include "EMath.h"
#include "Vertex_Output.h"

class MyUtils
{
public:
	//2d geometry
	static void GetBounds(const Vertex_Output vertices[3], Elite::FPoint2& min, Elite::FPoint2& max);
	
	//3d geometry
	static Elite::FMatrix4 MakeTransformation(const Elite::FPoint3& position, const Elite::FVector3& zAxis);
	static void RecalculateRotation(Elite::FMatrix4& transformMation, const Elite::FVector3& zAxis);
	static Elite::FMatrix4 ChangeCoordSystem(const Elite::FMatrix4& onb);

	//other
	template <class T>
	static T GetNextEnum(T current, T first, T last);
	static void PrintFeatureState(std::string description, bool state);
};

template<class T>
inline T MyUtils::GetNextEnum(T current, T first, T last)
{
	int currentIdx = static_cast<int>(current);
	if (++currentIdx > static_cast<int>(last))
		return first;
	return static_cast<T>(currentIdx);
}
