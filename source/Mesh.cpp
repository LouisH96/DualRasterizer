#include "pch.h"
#include "Mesh.h"

//Project includes
#include "ERenderer.h"
#include "MyUtils.h"

Mesh::Mesh(const std::vector<Vertex_Input>& vertices, const std::vector<uint32_t>& indices
	, DefaultEffect* pDefaultEffect, PartialCoverageEffect* pPartialCoverageEffect)
	: m_WorldMatrix{ FMatrix4::Identity() }
	, m_Velocity{}
	, m_AngularVelocity{}

	, m_pDiffuseMap{ nullptr }
	, m_pNormalMap{ nullptr }
	, m_pSpecularMap{ nullptr }
	, m_pGlossinessMap{ nullptr }
	, m_pPartialCoverageDiffuseMap{ nullptr }

	, m_pDefaultEffect{ pDefaultEffect }
	, m_pPartialCoverageEffect{ pPartialCoverageEffect }
	, m_CullMode{ CullMode::Back }
	, m_Shininess{ 10.0f }

	, m_VertexBuffer{ vertices }
	, m_IndexBuffer{ indices }
	, m_PrimitiveTopology{ PrimitiveTopology::TriangleList }
{
	//convert input vertices from left-handed system to right-handed
	for (Vertex_Input& v : m_VertexBuffer)
	{
		v.position.z = -v.position.z;
		v.normal.z = -v.normal.z;
		v.tangent.z = -v.tangent.z;
	}
}

Mesh::~Mesh()
{
	//textures
	if (m_pDiffuseMap) delete m_pDiffuseMap;
	if (m_pNormalMap) delete m_pNormalMap;
	if (m_pSpecularMap) delete m_pSpecularMap;
	if (m_pGlossinessMap) delete m_pGlossinessMap;
	if (m_pPartialCoverageDiffuseMap) delete m_pPartialCoverageDiffuseMap;

	//effects
	if (m_pDefaultEffect) delete m_pDefaultEffect;
	if (m_pPartialCoverageEffect) delete m_pPartialCoverageEffect;
}

void Mesh::Update(float deltaSec)
{
	m_WorldMatrix[3] += m_Velocity * deltaSec;
	m_WorldMatrix *= static_cast<FMatrix4>(MakeRotationZYX(
		m_AngularVelocity.x * deltaSec,
		m_AngularVelocity.y * deltaSec,
		m_AngularVelocity.z * deltaSec));
}

void Mesh::Render(const FMatrix4& onbMatrix, const FMatrix4& projectionMatrix, bool renderTransparency) const
{
	m_pDefaultEffect->Render(m_WorldMatrix, projectionMatrix, onbMatrix);

	if (renderTransparency && m_pPartialCoverageEffect)
		m_pPartialCoverageEffect->Render(m_WorldMatrix, projectionMatrix, Inverse(onbMatrix));
}

void Mesh::SetDiffuseMap(Texture* pDiffuseMap)
{
	if (m_pDiffuseMap)
		delete m_pDiffuseMap;

	m_pDiffuseMap = pDiffuseMap;
	m_pDefaultEffect->SetShaderResourceValue(static_cast<int>(DefaultEffect::ShaderResource::DiffuseMap), pDiffuseMap->GetResourceView());
}

void Mesh::SetNormalMap(Texture* pNormalMap)
{
	if (m_pNormalMap)
		delete m_pNormalMap;

	m_pNormalMap = pNormalMap;
	m_pDefaultEffect->SetShaderResourceValue(static_cast<int>(DefaultEffect::ShaderResource::NormalMap), pNormalMap->GetResourceView());
}

void Mesh::SetSpecularMap(Texture* pSpecularMap)
{
	if (m_pSpecularMap)
		delete m_pSpecularMap;

	m_pSpecularMap = pSpecularMap;
	m_pDefaultEffect->SetShaderResourceValue(static_cast<int>(DefaultEffect::ShaderResource::SpecularMap), pSpecularMap->GetResourceView());
}

void Mesh::SetGlossinessMap(Texture* pGlossinessMap)
{
	if (m_pGlossinessMap)
		delete m_pGlossinessMap;

	m_pGlossinessMap = pGlossinessMap;
	m_pDefaultEffect->SetShaderResourceValue(static_cast<int>(DefaultEffect::ShaderResource::GlossinessMap), pGlossinessMap->GetResourceView());
}

void Mesh::SetPartialCoverageDiffuseMap(Texture* pDiffuseMap)
{
	if (m_pPartialCoverageDiffuseMap)
		delete m_pPartialCoverageDiffuseMap;

	m_pPartialCoverageDiffuseMap = pDiffuseMap;
	m_pPartialCoverageEffect->SetShaderResourceValue(static_cast<int>(PartialCoverageEffect::ShaderResource::DiffuseMap), m_pPartialCoverageDiffuseMap->GetResourceView());
}

const Texture* Mesh::GetDiffuseMap() const
{
	return m_pDiffuseMap;
}

const Texture* Mesh::GetNormalMap() const
{
	return m_pNormalMap;
}

const Texture* Mesh::GetSpecularMap() const
{
	return m_pSpecularMap;
}

const Texture* Mesh::GetGlossinessMap() const
{
	return m_pGlossinessMap;
}

void Mesh::SetPosition(const FPoint3& position)
{
	m_WorldMatrix[3].x = position.x;
	m_WorldMatrix[3].y = position.y;
	m_WorldMatrix[3].z = position.z;
}

const FPoint3& Mesh::GetPosition() const
{
	return reinterpret_cast<const FPoint3&>(m_WorldMatrix[3]);
}

void Mesh::SetDirection(const FVector3& direction)
{
	m_WorldMatrix = MyUtils::MakeTransformation(GetPosition(), direction);
}

const FVector3& Mesh::GetDirection()
{
	return reinterpret_cast<const FVector3&>(m_WorldMatrix[2]);
}

void Mesh::SetVelocity(const FVector3& velocity)
{
	m_Velocity = velocity;
}

void Mesh::SetAngularVelocity(const FVector3& angularVelocity)
{
	m_AngularVelocity = angularVelocity;
}

void Mesh::SetEffectTechnique(DefaultEffect::Technique technique)
{
	m_pDefaultEffect->SetCurrentTechniqueIdx(static_cast<int>(technique));
	if (m_pPartialCoverageEffect)
		m_pPartialCoverageEffect->SetCurrentTechniqueIdx(static_cast<int>(technique));
}

void Mesh::SetCullMode(CullMode cullmode)
{
	m_CullMode = cullmode;
	m_pDefaultEffect->SetCullMode(static_cast<D3D11_CULL_MODE>(cullmode));
}

Mesh::CullMode Mesh::GetCullMode() const
{
	return m_CullMode;
}

void Mesh::SetPrimitiveTopology(PrimitiveTopology primitiveTopology)
{
	m_PrimitiveTopology = primitiveTopology;
}

Mesh::PrimitiveTopology Mesh::GetPrimitiveTopology() const
{
	return m_PrimitiveTopology;
}

const std::vector<Vertex_Input>& Mesh::GetVertexBuffer() const
{
	return m_VertexBuffer;
}

const std::vector<uint32_t>& Mesh::GetIndexBuffer() const
{
	return m_IndexBuffer;
}

const FMatrix4& Mesh::GetWorldMatrix() const
{
	return m_WorldMatrix;
}

float Mesh::GetShininess() const
{
	return m_Shininess;
}