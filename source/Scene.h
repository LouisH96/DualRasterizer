#pragma once

//STD includes
#include <vector>

//Project includes
#include "Mesh.h"

class Scene
{
public:
	Scene();
	~Scene();

	void Update(float deltaSec);

	void AddMesh(Mesh* pMesh);
	const std::vector<Mesh*>& GetMeshes() const;

	void SetCamera(Camera* pCamera);
	Camera* GetCamera() const;

	void TogglePause();
	bool IsPaused();

private:
	Camera* m_pCamera;
	std::vector<Mesh*> m_pMeshes;

	bool m_IsPaused;
};