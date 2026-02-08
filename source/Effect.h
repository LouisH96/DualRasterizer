#pragma once

// STD includes
#include <string>
#include <vector>

//DirectX includes
#include <dxgi.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <d3dx11effect.h>

//Project includes
#include "EMath.h"
#include "Vertex_Input.h"

using namespace Elite;

class Effect
{
public:
	Effect(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const std::wstring& shaderFile);
	virtual ~Effect();
	
	void SetMatrixValue(size_t index, const Elite::FMatrix4& matrix) const;
	void SetShaderResourceValue(size_t index, ID3D11ShaderResourceView* pView) const;

	size_t GetCurrentTechniqueIdx() const;
	void SetCurrentTechniqueIdx(size_t idx);

protected:
	HRESULT InitVertexLayout(const D3D11_INPUT_ELEMENT_DESC* pVertexDesc, uint32_t numElements);
	HRESULT InitVertexBuffer(const std::vector<Vertex_Input>& vertices);
	HRESULT InitIndexBuffer(const std::vector<uint32_t>& indices);

	size_t LoadTechnique(std::string name);
	size_t LoadMatrixVariable(std::string name);
	size_t LoadShaderResourceVariable(std::string name);

	void Render() const;
	ID3DX11EffectTechnique* GetTechnique(size_t index) const;

	ID3D11Device* m_pDevice;
	ID3D11DeviceContext* m_pDeviceContext;

private:
	ID3DX11Effect* m_pEffect;
	ID3D11InputLayout* m_pVertexLayout;
	ID3D11Buffer* m_pVertexBuffer;
	ID3D11Buffer* m_pIndexBuffer;
	uint32_t m_AmountIndices;

	size_t m_CurrentTechniqueIdx;
	std::vector<ID3DX11EffectTechnique*> m_Techniques;
	std::vector<ID3DX11EffectMatrixVariable*> m_Matrices;
	std::vector<ID3DX11EffectShaderResourceVariable*> m_Resources;

	static ID3DX11Effect* LoadEffect(ID3D11Device* pDevice, const std::wstring& assetFile);
};