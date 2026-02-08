#pragma once

//External includes
#include <SDL.h>

/*
	Struct to make code a little more readable
*/
struct MouseInput
{
	Uint32 mouseState;
	int deltaX;
	int deltaY;

	void Update();

	bool IsLeftBtnDown() const;
	bool IsRightBtnDown() const;
};