#pragma once
#include "SDL.h"
#include <stdexcept>

struct Windows
{
	Windows();
	~Windows() noexcept;

	SDL_Window* Get();
private:
	SDL_Window* window = nullptr;
};