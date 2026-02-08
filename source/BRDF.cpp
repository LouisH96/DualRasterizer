#include "pch.h"
#include "BRDF.h"

//Using namespaces
using namespace Elite;

RGBColor BRDF::Lambert(float diffuseReflectance, const RGBColor& diffuseColor)
{
	return diffuseColor * diffuseReflectance / float(E_PI);
}

RGBColor BRDF::Phong(const RGBColor& specularReflectance, float phongExp, const FVector3& lightDir, const FVector3& toViewer, const FVector3& normal)
{
	const float dot{ Dot(Reflect(lightDir, normal), toViewer) };

	if (dot > 0.0f)
		return specularReflectance * powf(dot, phongExp);
	else
		return { 0.f,0.f,0.f };
}