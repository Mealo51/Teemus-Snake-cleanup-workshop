#include "windows.hpp"

Windows::Windows()
{
	SDL_Init(SDL_INIT_EVERYTHING);
	window = SDL_CreateWindow("Base", 0, 0, 0, 0, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);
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