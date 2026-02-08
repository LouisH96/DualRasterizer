#pragma once

//Project includes
#include "Scene.h"
#include "ERenderer.h"

class SceneFactory
{
public:
	static Scene* CreateVehicleScene(Elite::Renderer* pRenderer);
};