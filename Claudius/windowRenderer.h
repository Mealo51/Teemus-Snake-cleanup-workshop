#pragma once
#include "SDL.h"
#include <stdexcept>
#include "windows.hpp"

struct Renderer
{
	Renderer( Windows& ptr);
	Renderer() = delete;
	~Renderer() noexcept;

	SDL_Renderer* getRender() { return renderer; }
private:
	SDL_Renderer* renderer = nullptr;
};