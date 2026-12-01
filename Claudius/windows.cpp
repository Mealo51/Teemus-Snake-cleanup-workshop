#include "windows.hpp"

Windows::Windows(const int w, const int h)
{
	window = SDL_CreateWindow("Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);
	if (window == nullptr)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

Windows::~Windows() noexcept 
{
	SDL_DestroyWindow(window);
}

SDL_Window* Windows::Get() const noexcept
{
	return window;
}