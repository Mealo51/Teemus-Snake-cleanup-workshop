#pragma once
#include "SDL.h"
#include <stdexcept>
#include "windows.hpp"

struct Renderer
{
	Renderer(const Windows& ptr);
	Renderer() = delete;
	~Renderer() noexcept;

	SDL_Renderer* Get() const noexcept{ return renderer; }
private:
	SDL_Renderer* renderer = nullptr;
};