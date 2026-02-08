#pragma once

//Project includes
#include "EMath.h"
#include "ERGBColor.h"

class BRDF
{
public:
	static Elite::RGBColor Lambert(float diffuseReflectance, const Elite::RGBColor& diffuseColor);
	static Elite::RGBColor Phong(const Elite::RGBColor& specularReflectance, float phongExp, const Elite::FVector3& lightDir, const Elite::FVector3& toViewer, const Elite::FVector3& normal);
};