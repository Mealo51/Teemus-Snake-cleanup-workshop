#pragma once
#include "SDL.h"
#include <stdexcept>

struct Windows
{
	Windows();
	~Windows() noexcept;

	SDL_Window* GetWindow();
private:
	SDL_Window* window = nullptr;
};