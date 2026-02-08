#include "pch.h"
#include "MouseInput.h"

void MouseInput::Update()
{
	mouseState = SDL_GetRelativeMouseState(&deltaX, &deltaY);
}

bool MouseInput::IsLeftBtnDown() const
{
	return mouseState & SDL_BUTTON_LMASK;
}

bool MouseInput::IsRightBtnDown() const
{
	return mouseState & SDL_BUTTON_RMASK;
}
