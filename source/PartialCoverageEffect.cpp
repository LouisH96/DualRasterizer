#include "pch.h"
#include "PartialCoverageEffect.h"

PartialCoverageEffect::PartialCoverageEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile
	, const std::vector<Vertex_Input>& vertices, const std::vector<uint32_t>& indices)
	: Effect{ pDevice, pContext, shaderFile }
{
	//Load Techniques
	LoadTechnique("Technique_SamPoint");
	LoadTechnique("Technique_SamLinear");
	LoadTechnique("Technique_SamAnisotropic");

	//Load Matrices
	LoadMatrixVariable("gWorldViewProj");

	//Load Textures
	LoadShaderResourceVariable("gDiffuseMap");

	//Create Vertex Layout
	HRESULT result = S_OK;
	static const uint32_t numElements{ 5 };
	D3D11_INPUT_ELEMENT_DESC vertexDesc[numElements]{};

	vertexDesc[0].SemanticName = "POSITION";
	vertexDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	vertexDesc[0].AlignedByteOffset = 0;
	vertexDesc[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	vertexDesc[1].SemanticName = "COLOR";
	vertexDesc[1].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	vertexDesc[1].AlignedByteOffset = 12;
	vertexDesc[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	vertexDesc[2].SemanticName = "TEXCOORD";
	vertexDesc[2].Format = DXGI_FORMAT_R32G32_FLOAT;
	vertexDesc[2].AlignedByteOffset = 24;
	vertexDesc[2].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	vertexDesc[3].SemanticName = "NORMAL";
	vertexDesc[3].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	vertexDesc[3].AlignedByteOffset = 32;
	vertexDesc[3].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	vertexDesc[4].SemanticName = "TANGENT";
	vertexDesc[4].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	vertexDesc[4].AlignedByteOffset = 44;
	vertexDesc[4].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;

	result = Effect::InitVertexLayout(vertexDesc, numElements);
	if (FAILED(result))
		std::wcout << L"Init inputLayout failed.\n";

	result = Effect::InitVertexBuffer(vertices);
	if (FAILED(result))
		std::wcout << L"Init vertixbuffer failed.\n";

	result = Effect::InitIndexBuffer(indices);
	if (FAILED(result))
		std::wcout << L"Init indexbuffer failed.\n";
}

void PartialCoverageEffect::Render(const FMatrix4& worldMatrix, const FMatrix4& projectionMatrix, const FMatrix4& viewMatrix) const
{
	SetMatrixValue(static_cast<int>(PartialCoverageEffect::Matrix::WorldViewProj), projectionMatrix * viewMatrix * worldMatrix);

	Effect::Render();
}
