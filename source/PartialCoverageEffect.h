#pragma once

//Project include
#include "Effect.h"

class PartialCoverageEffect
	: public Effect
{
public:
	enum class Technique {
		SamPoint = 0, SamLinear = 1, SamAnisotropic = 2
	};
	enum class Matrix {
		WorldViewProj = 0
	};
	enum class ShaderResource {
		DiffuseMap = 0
	};

public:
	PartialCoverageEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile
		, const std::vector<Vertex_Input>& vertices, const std::vector<uint32_t>& indices);

	void Render(const FMatrix4& worldMatrix, const FMatrix4& projectionMatrix, const FMatrix4& viewMatrix) const;
};