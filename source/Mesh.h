#pragma once
#pragma once

//STD includes
#include <vector>
#include <string>

//DirectX includes
#include <d3d11.h>

//Project includes
#include "Camera.h"
#include "DefaultEffect.h"
#include "PartialCoverageEffect.h"
#include "Texture.h"
#include "Vertex_Input.h"

class Mesh
{
public:
	enum class CullMode {
		None = 1, Front = 2, Back = 3
		, First = None, Last = Back
	};
	enum class PrimitiveTopology
	{
		TriangleList, TriangleStrip
	};
public:
	Mesh(const std::vector<Vertex_Input>& vertexBuffer, const std::vector<uint32_t>& indexBuffer
		, DefaultEffect* pEffect, PartialCoverageEffect* pPartialCoverageEffect = nullptr);
	~Mesh();

	void Update(float deltaSec);
	void Render(const FMatrix4& onbMatrix, const FMatrix4& projectionMatrix, bool renderTransparency) const;

	//-- Location & Movement --
	void SetPosition(const FPoint3& position);
	void SetDirection(const FVector3& direction);
	void SetVelocity(const FVector3& velocity);
	void SetAngularVelocity(const FVector3& angularVelocity);
	const FPoint3& GetPosition() const;
	const FVector3& GetDirection();
	const FMatrix4& GetWorldMatrix() const;

	//-- Textures --
	void SetDiffuseMap(Texture* pDiffuseMap);
	void SetNormalMap(Texture* pNormalMap);
	void SetSpecularMap(Texture* pSpecularMap);
	void SetGlossinessMap(Texture* pGlossinessMap);
	void SetPartialCoverageDiffuseMap(Texture* pDiffuseMap);
	const Texture* GetDiffuseMap() const;
	const Texture* GetNormalMap() const;
	const Texture* GetSpecularMap() const;
	const Texture* GetGlossinessMap() const;

	//-- Render Settings --
	void SetEffectTechnique(DefaultEffect::Technique technique);
	void SetCullMode(CullMode cullmode);
	CullMode GetCullMode() const;
	float GetShininess() const;

	//-- Vertex Data --
	const std::vector<Vertex_Input>& GetVertexBuffer() const;
	const std::vector<uint32_t>& GetIndexBuffer() const;
	void SetPrimitiveTopology(PrimitiveTopology primitiveTopology);
	PrimitiveTopology GetPrimitiveTopology() const;

private:
	//-- Location & Movement --
	FMatrix4 m_WorldMatrix;
	FVector3 m_Velocity;
	FVector3 m_AngularVelocity;

	//-- Textures --
	Texture* m_pDiffuseMap;
	Texture* m_pNormalMap;
	Texture* m_pSpecularMap;
	Texture* m_pGlossinessMap;
	Texture* m_pPartialCoverageDiffuseMap;

	//-- Render Settings --
	DefaultEffect* m_pDefaultEffect;
	PartialCoverageEffect* m_pPartialCoverageEffect;
	CullMode m_CullMode;
	float m_Shininess;

	//-- Vertex Data --
	std::vector<Vertex_Input> m_VertexBuffer;
	std::vector<uint32_t> m_IndexBuffer;
	PrimitiveTopology m_PrimitiveTopology = PrimitiveTopology::TriangleList;
};