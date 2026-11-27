#pragma once
#include "SDL.h"
#include <stdexcept>

struct Windows
{
	Windows();
	~Windows() noexcept;

	SDL_Window* Get() const noexcept;
private:
	SDL_Window* window = nullptr;
};