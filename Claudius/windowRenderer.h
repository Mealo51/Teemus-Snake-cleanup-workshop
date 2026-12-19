#pragma once
#include "SDL.h"
#include <stdexcept>
#include "windows.hpp"

struct Renderer
{
	Renderer(const Windows& ptr);
	Renderer() = delete;
	~Renderer() noexcept;
	Renderer(const Renderer&) = delete;
	Renderer& operator=(const Renderer&) = delete;
	Renderer(Renderer&&) = delete;
	Renderer& operator=(Renderer&&) = delete;

	SDL_Renderer* Get() const noexcept{ return renderer; }
private:
	SDL_Renderer* renderer = nullptr;
};
