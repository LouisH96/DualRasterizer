#pragma once

//Project includes
#include "Effect.h"

class DefaultEffect
	: public Effect
{
public:
	enum class Technique {
		SamPoint = 0, SamLinear = 1, SamAnisotropic = 2
	};
	enum class Matrix {
		World = 0, InvTransWorld = 1, WorldViewProj = 2, ViewInverse = 3
	};
	enum class ShaderResource {
		DiffuseMap = 0, NormalMap = 1, SpecularMap = 2, GlossinessMap = 3
	};

public:
	DefaultEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile
		, const std::vector<Vertex_Input>& vertices, const std::vector<uint32_t>& indices);
	virtual ~DefaultEffect();

	void Render(const FMatrix4& worldMatrix, const FMatrix4& projectionMatrix, const FMatrix4& onbMatrix) const;
	void SetCullMode(D3D11_CULL_MODE cullmode);

private:
	ID3D11RasterizerState* m_pRasterizerState;
};