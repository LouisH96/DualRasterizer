#include "pch.h"
#include "DefaultEffect.h"

DefaultEffect::DefaultEffect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile
	, const std::vector<Vertex_Input>& vertices, const std::vector<uint32_t>& indices)
	: Effect{ pDevice, pContext, shaderFile }
{
	//Load Techniques
	LoadTechnique("Technique_SamPoint");
	LoadTechnique("Technique_SamLinear");
	LoadTechnique("Technique_SamAnisotropic");

	//Load Matrices
	LoadMatrixVariable("gWorldMatrix");
	LoadMatrixVariable("gInvTransWorldMatrix");
	LoadMatrixVariable("gWorldViewProj");
	LoadMatrixVariable("gViewInverse");

	//Load Textures
	LoadShaderResourceVariable("gDiffuseMap");
	LoadShaderResourceVariable("gNormalMap");
	LoadShaderResourceVariable("gSpecularMap");
	LoadShaderResourceVariable("gGlossinessMap");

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

	SetCullMode(D3D11_CULL_MODE::D3D11_CULL_BACK);
}

DefaultEffect::~DefaultEffect()
{
	m_pRasterizerState->Release();
}

void DefaultEffect::Render(const FMatrix4& worldMatrix, const FMatrix4& projectionMatrix, const FMatrix4& onbMatrix) const
{
	SetMatrixValue(static_cast<int>(DefaultEffect::Matrix::World), worldMatrix);
	SetMatrixValue(static_cast<int>(DefaultEffect::Matrix::InvTransWorld), Inverse(Transpose(worldMatrix)));
	SetMatrixValue(static_cast<int>(DefaultEffect::Matrix::WorldViewProj), projectionMatrix * Inverse(onbMatrix)* worldMatrix);
	SetMatrixValue(static_cast<int>(DefaultEffect::Matrix::ViewInverse), onbMatrix);

	//Set rasterizer state
	m_pDeviceContext->RSSetState(m_pRasterizerState);

	Effect::Render();
}


void DefaultEffect::SetCullMode(D3D11_CULL_MODE cullmode)
{
	if (m_pRasterizerState)
		m_pRasterizerState->Release();

	D3D11_RASTERIZER_DESC rasterizerDesc{};
	rasterizerDesc.FillMode = D3D11_FILL_MODE::D3D11_FILL_SOLID;
	rasterizerDesc.FrontCounterClockwise = true;
	rasterizerDesc.CullMode = cullmode;
	m_pDevice->CreateRasterizerState(&rasterizerDesc, &m_pRasterizerState);
}
