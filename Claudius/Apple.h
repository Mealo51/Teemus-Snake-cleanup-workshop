#pragma once

#include "Rectangle.h"
#include "Transform.h"
#include <SDL.h>
#include "Constants.h"

struct RenderManager;

struct Apple
{

	Apple();
	void Render(RenderManager& renderManager);
	void Initialize(unsigned int width, unsigned int height);

	Rectangle rect;
	SDL_Color color;
	Transform trans;

	bool new_apple = false;
};