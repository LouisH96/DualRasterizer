#include "pch.h"
#include "Effect.h"

//STD includes
#include <sstream>

Effect::Effect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile)
	: m_pDevice{ pDevice }
	, m_pDeviceContext{ pContext }
	, m_pEffect{ LoadEffect(pDevice, shaderFile) }
	, m_CurrentTechniqueIdx{ 0 }
{
}

Effect::~Effect()
{
	m_pIndexBuffer->Release();
	m_pVertexBuffer->Release();
	m_pVertexLayout->Release();

	for (ID3DX11EffectShaderResourceVariable* pResourceView : m_Resources)
		if (pResourceView) pResourceView->Release();
	m_Resources.clear();

	for (ID3DX11EffectMatrixVariable* pMatrix : m_Matrices)
		if (pMatrix) pMatrix->Release();
	m_Matrices.clear();

	for (ID3DX11EffectTechnique* pTechnique : m_Techniques)
		if (pTechnique) pTechnique->Release();
	m_Techniques.clear();

	m_pEffect->Release();
}

size_t Effect::GetCurrentTechniqueIdx() const
{
	return m_CurrentTechniqueIdx;
}

void Effect::SetCurrentTechniqueIdx(size_t idx)
{
	if (idx >= m_Techniques.size())
		return;

	m_CurrentTechniqueIdx = idx;
}

ID3DX11EffectTechnique* Effect::GetTechnique(size_t index) const
{
	if (index >= m_Techniques.size())
		return nullptr;

	return m_Techniques[index];
}

size_t Effect::LoadTechnique(std::string name)
{
	ID3DX11EffectTechnique* pTechnique = m_pEffect->GetTechniqueByName(name.c_str());

	if (pTechnique->IsValid())
	{
		m_Techniques.push_back(pTechnique);
		return m_Techniques.size() - 1;
	}
	else
	{
		std::wcout << L"Technique(" << name.c_str() << L") could not be loaded.";
		return -1;
	}
}

size_t Effect::LoadMatrixVariable(std::string name)
{
	ID3DX11EffectMatrixVariable* pMatrix = m_pEffect->GetVariableByName(name.c_str())->AsMatrix();

	if (pMatrix->IsValid())
	{
		m_Matrices.push_back(pMatrix);
		return m_Matrices.size() - 1;
	}
	else
	{
		std::wcout << L"MatrixVariable(" << name.c_str() << L") could not be loaded.";
		return -1;
	}
}

size_t Effect::LoadShaderResourceVariable(std::string name)
{
	ID3DX11EffectShaderResourceVariable* pResource = m_pEffect->GetVariableByName(name.c_str())->AsShaderResource();

	if (pResource->IsValid())
	{
		m_Resources.push_back(pResource);
		return m_Resources.size() - 1;
	}
	else
	{
		std::wcout << L"ShaderResourceVariable(" << name.c_str() << L") could not be loaded.";
		return -1;
	}
}

HRESULT Effect::InitVertexLayout(const D3D11_INPUT_ELEMENT_DESC* pVertexDesc, uint32_t numElements)
{
	HRESULT result = S_OK;
	D3DX11_PASS_DESC passDesc;
	GetTechnique(0)->GetPassByIndex(0)->GetDesc(&passDesc);
	result = m_pDevice->CreateInputLayout(
		pVertexDesc,
		numElements,
		passDesc.pIAInputSignature,
		passDesc.IAInputSignatureSize,
		&m_pVertexLayout);
	return result;
}

HRESULT Effect::InitVertexBuffer(const std::vector<Vertex_Input>& vertices)
{
	HRESULT result = S_OK;
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(Vertex_Input) * (uint32_t)vertices.size();
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = 0;
	bd.MiscFlags = 0;
	D3D11_SUBRESOURCE_DATA initData = { 0 };
	initData.pSysMem = vertices.data();
	result = m_pDevice->CreateBuffer(&bd, &initData, &m_pVertexBuffer);
	return result;
}

HRESULT Effect::InitIndexBuffer(const std::vector<uint32_t>& indices)
{
	HRESULT result = S_OK;
	D3D11_BUFFER_DESC bd = {};
	m_AmountIndices = (uint32_t)indices.size();
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(uint32_t) * m_AmountIndices;
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bd.CPUAccessFlags = 0;
	bd.MiscFlags = 0;
	D3D11_SUBRESOURCE_DATA initData = { 0 };
	initData.pSysMem = indices.data();
	result = m_pDevice->CreateBuffer(&bd, &initData, &m_pIndexBuffer);
	return result;
}

void Effect::SetMatrixValue(size_t index, const Elite::FMatrix4& matrix) const
{
	if (index >= m_Matrices.size())
	{
		std::wcout << L"Matrix index out of range.";
		return;
	}

	m_Matrices[index]->SetMatrix(reinterpret_cast<const float*>(&matrix));
}

void Effect::SetShaderResourceValue(size_t index, ID3D11ShaderResourceView* pView) const
{
	if (index >= m_Resources.size())
	{
		std::wcout << L"ShaderResource index out of range.";
		return;
	}

	m_Resources[index]->SetResource(pView);
}

void Effect::Render() const
{
	//Set vertex buffer
	UINT stride = sizeof(Vertex_Input);
	UINT offset = 0;
	m_pDeviceContext->IASetVertexBuffers(0, 1, &m_pVertexBuffer, &stride, &offset);

	//Set index buffer
	m_pDeviceContext->IASetIndexBuffer(m_pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);

	//Set the input layout
	m_pDeviceContext->IASetInputLayout(m_pVertexLayout);

	//Set primitive topology
	m_pDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	ID3DX11EffectTechnique* pTechnique = GetTechnique(m_CurrentTechniqueIdx);
	D3DX11_TECHNIQUE_DESC techDesc;
	pTechnique->GetDesc(&techDesc);
	for (UINT p = 0; p < techDesc.Passes; ++p)
	{
		pTechnique->GetPassByIndex(p)->Apply(0, m_pDeviceContext);
		m_pDeviceContext->DrawIndexed(m_AmountIndices, 0, 0);
	}
}

ID3DX11Effect* Effect::LoadEffect(ID3D11Device* pDevice, const std::wstring& assetFile)
{
	HRESULT result = S_OK;
	ID3D10Blob* pErrorBlob = nullptr;
	ID3DX11Effect* pEffect;

	DWORD shaderFlags = 0;
#if defined(DEBUG) || defined(_DEBUG)
	shaderFlags |= D3DCOMPILE_DEBUG;
	shaderFlags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	result = D3DX11CompileEffectFromFile(assetFile.c_str(),
		nullptr,
		nullptr,
		shaderFlags,
		0,
		pDevice,
		&pEffect,
		&pErrorBlob);

	if (FAILED(result))
	{
		if (pErrorBlob != nullptr)
		{
			char* pErrors = (char*)pErrorBlob->GetBufferPointer();

			std::wstringstream ss;
			for (unsigned int i = 0; i < pErrorBlob->GetBufferSize(); i++)
				ss << pErrors[i];

			OutputDebugStringW(ss.str().c_str());
			pErrorBlob->Release();
			pErrorBlob = nullptr;

			std::wcout << ss.str() << std::endl;
		}
		else
		{
			std::wstringstream ss;
			ss << "EffectLoader: Failed to CreateEffectFromFile!\nPath: " << assetFile;
			std::wcout << ss.str() << std::endl;
			return nullptr;
		}
	}

	return pEffect;
}
