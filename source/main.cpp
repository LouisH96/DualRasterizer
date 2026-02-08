#include "pch.h"
#undef main

//Standard includes
#include <iostream>

//Project includes
#include "ETimer.h"
#include "ERenderer.h"
#include "MouseInput.h"
#include "Camera.h"
#include "SceneFactory.h"
#include "MyUtils.h"

void ShutDown(SDL_Window* pWindow)
{
	SDL_DestroyWindow(pWindow);
	SDL_Quit();
}

void PrintInstructions()
{
	std::cout << "----Shortcuts---\n";
	std::cout << " I: Show Shortcuts\n";
	std::cout << " V: Show FPS\n";
	std::cout << " P: Pause/Unpause\n";
	std::cout << " R: DirectX/SR\n";
	std::cout << " C: Cull Mode\n";
	std::cout << "  -DirectX only-\n";
	std::cout << " T: Transparency\n";
	std::cout << " F: Texture Sampling State\n";
	std::cout << "  -SR only-\n";
	std::cout << " G: Depthbuffer\n";
	std::cout << " H: Diffuse Color\n";
	std::cout << " J: Lambert Cosine\n";
	std::cout << " K: Normal Map\n";
	std::cout << " L: Specular Map\n";
	std::cout << "-----------------\n";
}

int main(int argc, char* args[])
{
	//Unreferenced parameters
	(void)argc;
	(void)args;

	//Create window + surfaces
	SDL_Init(SDL_INIT_VIDEO);

	const uint32_t width = 640;
	const uint32_t height = 480;
	SDL_Window* pWindow = SDL_CreateWindow(
		"DualRasterizer - Louis Herman",
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		width, height, 0);

	if (!pWindow)
		return 1;

	//Initialize "framework"
	auto pTimer{ std::make_unique<Elite::Timer>() };
	auto pRenderer{ std::make_unique<Elite::Renderer>(pWindow) };
	MouseInput mouseInput{};

	//Initialize scene
	Scene* pScene = SceneFactory::CreateVehicleScene(pRenderer.get());
	pRenderer->SetScene(pScene);

	//Start loop
	pTimer->Start();
	float printTimer = 0.f;
	bool isLooping = true;
	PrintInstructions();

	//Toggleable settings
	bool showFPS = true;
	Mesh::CullMode currentCullMode = Mesh::CullMode::Back;
	DefaultEffect::Technique currentTechnique = DefaultEffect::Technique::SamPoint;

	while (isLooping)
	{
		//--------- Get input events ---------
		SDL_Event e;
		while (SDL_PollEvent(&e))
		{
			switch (e.type)
			{
			case SDL_QUIT:
				isLooping = false;
				break;
			case SDL_KEYUP:
				if (e.key.keysym.scancode == SDL_SCANCODE_I)
				{
					PrintInstructions();
				}
				if (e.key.keysym.scancode == SDL_SCANCODE_V)
				{
					showFPS = !showFPS;
					MyUtils::PrintFeatureState("Show FPS", showFPS);
				}
				if (e.key.keysym.scancode == SDL_SCANCODE_P)
				{
					pScene->TogglePause();
					MyUtils::PrintFeatureState("Pause", pScene->IsPaused());
				}
				if (e.key.keysym.scancode == SDL_SCANCODE_R)
				{
					if (pRenderer->ToggleDirectX())
						std::cout << "Showing DirectX\n";
					else
						std::cout << "Showing Software Rasterizer\n";
				}
				if (e.key.keysym.scancode == SDL_SCANCODE_C)
				{
					currentCullMode = MyUtils::GetNextEnum(currentCullMode, Mesh::CullMode::First, Mesh::CullMode::Last);
					for (Mesh* m : pScene->GetMeshes())
						m->SetCullMode(currentCullMode);
					if (currentCullMode == Mesh::CullMode::Back)
						std::cout << "CullMode Back\n";
					if (currentCullMode == Mesh::CullMode::Front)
						std::cout << "CullMode Front\n";
					if (currentCullMode == Mesh::CullMode::None)
						std::cout << "CullMode None\n";
				}
				if (pRenderer->IsUsingDirectX())
				{
					if (e.key.keysym.scancode == SDL_SCANCODE_T)
					{
						pRenderer->ToggleFeature(Renderer::Feature::UseTransparency);
						MyUtils::PrintFeatureState("Transparency", pRenderer->HasFeature(Renderer::Feature::UseTransparency));
					}
					if (e.key.keysym.scancode == SDL_SCANCODE_F)
					{
						currentTechnique = MyUtils::GetNextEnum(currentTechnique, DefaultEffect::Technique::SamPoint, DefaultEffect::Technique::SamAnisotropic);
						for (Mesh* m : pScene->GetMeshes())
							m->SetEffectTechnique(currentTechnique);
						if (currentTechnique == DefaultEffect::Technique::SamPoint)
							std::cout << "SamplerState Point\n";
						if (currentTechnique == DefaultEffect::Technique::SamLinear)
							std::cout << "SamplerState Linear\n";
						if (currentTechnique == DefaultEffect::Technique::SamAnisotropic)
							std::cout << "SamplerState Anisotropic\n";
					}
				}
				else
				{
					if (e.key.keysym.scancode == SDL_SCANCODE_G)
					{
						pRenderer->ToggleFeature(Renderer::Feature::RenderDepth);
						MyUtils::PrintFeatureState("RenderDepth", pRenderer->HasFeature(Renderer::Feature::RenderDepth));
					}
					if (e.key.keysym.scancode == SDL_SCANCODE_H)
					{
						pRenderer->ToggleFeature(Renderer::Feature::UseDiffuse);
						MyUtils::PrintFeatureState("Diffuse", pRenderer->HasFeature(Renderer::Feature::UseDiffuse));
					}
					if (e.key.keysym.scancode == SDL_SCANCODE_J)
					{
						pRenderer->ToggleFeature(Renderer::Feature::UseLambertCos);
						MyUtils::PrintFeatureState("Lambert Cosine", pRenderer->HasFeature(Renderer::Feature::UseLambertCos));
					}
					if (e.key.keysym.scancode == SDL_SCANCODE_K)
					{
						pRenderer->ToggleFeature(Renderer::Feature::UseNormalMap);
						MyUtils::PrintFeatureState("Normal Map", pRenderer->HasFeature(Renderer::Feature::UseNormalMap));
					}
					if (e.key.keysym.scancode == SDL_SCANCODE_L)
					{
						pRenderer->ToggleFeature(Renderer::Feature::UseSpecular);
						MyUtils::PrintFeatureState("Specular", pRenderer->HasFeature(Renderer::Feature::UseSpecular));
					}
				}
				break;
			}
		}

		//--------- Update --------
		mouseInput.Update();
		pScene->GetCamera()->HandleMouseInput(mouseInput);
		pScene->Update(pTimer->GetElapsed());

		//--------- Render ---------
		pRenderer->Render();

		//--------- Timer ---------
		pTimer->Update();
		printTimer += pTimer->GetElapsed();
		if (printTimer >= 1.f)
		{
			printTimer = 0.f;
			if (showFPS)
				std::cout << "FPS: " << pTimer->GetFPS() << std::endl;
		}
	}
	pTimer->Stop();

	//Shutdown "framework"
	delete pScene;
	ShutDown(pWindow);
	return 0;
}