#include "pch.h"
#include "Scene.h"

//Project includes

Scene::Scene()
	: m_pMeshes{}
	, m_pCamera{}
	, m_IsPaused{ false }
{
}

Scene::~Scene()
{
	for (Mesh* pMesh : m_pMeshes)
		if (pMesh)
			delete pMesh;

	if (m_pCamera)
		delete m_pCamera;
}

void Scene::Update(float deltaSec)
{
	if (!m_IsPaused)
		for (Mesh* pMesh : m_pMeshes)
			pMesh->Update(deltaSec);
}

void Scene::AddMesh(Mesh* pMesh)
{
	m_pMeshes.push_back(pMesh);
}

const std::vector<Mesh*>& Scene::GetMeshes() const
{
	return m_pMeshes;
}

void Scene::SetCamera(Camera* pCamera)
{
	m_pCamera = pCamera;
}

Camera* Scene::GetCamera() const
{
	return m_pCamera;
}

void Scene::TogglePause()
{
	m_IsPaused = !m_IsPaused;
}

bool Scene::IsPaused()
{
	return m_IsPaused;
}
