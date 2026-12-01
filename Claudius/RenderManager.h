#pragma once

#include <vector>
#include "SDL.h"

struct Sprite;
struct Transform;
struct Rectangle;

struct RenderImpl
{
	SDL_Renderer* renderer;

};

struct RenderManager
{
	struct RectEntry
	{
		const Rectangle& rect;
		const SDL_Color& color;
		const Transform& trans;
	};


	void Render(const Sprite& sprite, const Transform& trans);
	void Render(const Rectangle& rect, const SDL_Color& color, const Transform& trans);
	void Clear();

	std::vector<RectEntry> rectEntries;
};
