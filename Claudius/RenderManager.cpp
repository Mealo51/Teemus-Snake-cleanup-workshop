#include "RenderManager.h"

// RenderManager

void RenderManager::Render(const Rectangle& rect, const SDL_Color& color, const Transform& trans)
{
	rectEntries.push_back({ rect, color, trans });
}

void RenderManager::Clear()
{
	spriteEntries.clear();
	rectEntries.clear();
}