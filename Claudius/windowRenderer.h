#pragma once
#include "SDL.h"
#include <stdexcept>
#include "windows.hpp"

struct Renderer
{
	Renderer();
	~Renderer() noexcept;

private:
	SDL_Renderer* renderer = nullptr;
};