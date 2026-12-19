#include "windowRenderer.h"

Renderer::Renderer(const Windows& ptr)
{
	renderer = SDL_CreateRenderer(ptr.Get(), -1,
		SDL_RendererFlags::SDL_RENDERER_ACCELERATED | SDL_RendererFlags::SDL_RENDERER_PRESENTVSYNC);
	if (renderer == nullptr)
	{
		throw std::runtime_error(SDL_GetError());
	}
}

Renderer::~Renderer()noexcept
{
	SDL_DestroyRenderer(renderer);
}
