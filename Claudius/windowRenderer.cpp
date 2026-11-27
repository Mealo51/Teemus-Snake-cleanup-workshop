#include "windowRenderer.h"

Renderer::Renderer()
{
	SDL_Renderer* renderer = SDL_CreateRenderer(windowptr, -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);
	if (renderer == nullptr)
	{
		const char* error = SDL_GetError();
	}
}

Renderer::~Renderer()noexcept
{

}