#pragma once

#include <vector>
#include "SDL.h"

struct Sprite;
struct Transform;
struct Rectangle;
struct Color;

struct RenderImpl
{
	SDL_Renderer* renderer;

};

struct RenderManager
{
	struct SpriteEntry
	{
		const Sprite& sprite;
		const Transform& trans;
	};

	struct RectEntry
	{
		const Rectangle& rect;
		const Color& color;
		const Transform& trans;
	};


	void Render(const Sprite& sprite, const Transform& trans);
	void Render(const Rectangle& rect, const Color& color, const Transform& trans);
	void Clear();

	std::vector<SpriteEntry> spriteEntries;
	std::vector<RectEntry> rectEntries;
};
