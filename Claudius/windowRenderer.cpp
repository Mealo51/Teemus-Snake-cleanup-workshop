#include "windowRenderer.h"

Renderer::Renderer(Windows ptr)
{
	renderer = SDL_CreateRenderer(ptr.GetWindow(), -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);
	if (renderer == nullptr)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

Renderer::~Renderer()noexcept
{
	SDL_DestroyRenderer(renderer);
}