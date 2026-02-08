#include "pch.h"
#include "SceneFactory.h"

//Project includes
#include "ObjReader.h"
#include "DefaultEffect.h"

Scene* SceneFactory::CreateVehicleScene(Elite::Renderer* pRenderer)
{
	//Camera
	Camera* pCamera = new Camera({ 0.f,5.f,-65.f }, { 0.f,0.f,1.f }, pRenderer->GetAspectRatio(), 60.f);

	//PartialCoverage mesh
	std::vector<Vertex_Input> vertices{};
	std::vector<uint32_t> indices{};
	ObjReader PCReader{ "Resources/fireFX.obj", vertices, indices };
	PartialCoverageEffect* pPartialCoverageEffect = new PartialCoverageEffect(pRenderer->GetDevice(), pRenderer->GetDeviceContext()
		, L"Resources/PartialCoverage.fx", vertices, indices);

	//Mesh
	vertices.clear();
	indices.clear();
	ObjReader reader{ "Resources/vehicle.obj", vertices, indices };
	DefaultEffect* pDefaultEffect = new DefaultEffect(pRenderer->GetDevice(), pRenderer->GetDeviceContext()
		, L"Resources/PosCol3D.fx", vertices, indices);

	Mesh* pVehicle = new Mesh(vertices, indices, pDefaultEffect, pPartialCoverageEffect);
	pVehicle->SetDiffuseMap(new Texture("Resources/vehicle_diffuse.png", pRenderer->GetDevice()));
	pVehicle->SetNormalMap(new Texture("Resources/vehicle_normal.png", pRenderer->GetDevice()));
	pVehicle->SetSpecularMap(new Texture("Resources/vehicle_specular.png", pRenderer->GetDevice()));
	pVehicle->SetGlossinessMap(new Texture("Resources/vehicle_gloss.png", pRenderer->GetDevice()));
	pVehicle->SetPartialCoverageDiffuseMap(new Texture("Resources/fireFX_diffuse.png", pRenderer->GetDevice()));
	pVehicle->SetAngularVelocity({ 0.f,-1.f,0.f });

	//Scene
	Scene* pScene = new Scene();
	pScene->AddMesh(pVehicle);
	pScene->SetCamera(pCamera);

	return pScene;
}
