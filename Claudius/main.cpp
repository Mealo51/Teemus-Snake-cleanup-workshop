#include "SDL.h"
#include "RenderManager.h"
#include "ResourceManager.h"
#include "Game.h"
#include "Sprite.h"
#include "Transform.h"
#include "Image.h"
#include "windows.hpp"
#include "windowRenderer.h"
#include "Constants.h"
#include "SDLInit.h"

#undef main


void DrawFrame(SDL_Renderer* renderer, const RenderManager& renderManager)
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	for (const auto& entry : renderManager.rectEntries)
	{
		SDL_SetRenderDrawColor(renderer, entry.color.r, entry.color.g, entry.color.b, entry.color.a);
		SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
					   static_cast<int>(entry.trans.position.y),
					   entry.rect.w,
					   entry.rect.h };
		//SDL_RenderDrawRect(renderer, &rect);	// <- If you want to draw the "outline" of the rectangle.
		SDL_RenderFillRect(renderer, &rect);  // <- If you want to draw a "filled" rectangle. 
	}
	SDL_RenderPresent(renderer);
}

int main()
{
	auto SDLinit(SDL_INIT_EVERYTHING);

	auto wind = Windows();

	auto rend = Renderer(wind);

	bool running = true;
	
	RenderManager renderManager;
	ResourceImpl resourceImpl(rend.Get());
	ResourceManager resourceManager(resourceImpl);
	Game game(resourceManager);

	int width = 500;
	int height = 500;
	std::string title = "";
	game.Enter(width, height, title);
	SDL_SetWindowSize(wind.Get(), width, height);
	SDL_SetWindowTitle(wind.Get(), title.c_str());
	SDL_SetWindowPosition(wind.Get(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	
	while (running)
	{
		SDL_Event e;
		while (SDL_PollEvent(&e))
		{
			switch (e.type)
			{
			case SDL_QUIT: running = false; break;
			case SDL_KEYDOWN: game.OnKeyDown(e.key.keysym.sym); break;
			case SDL_KEYUP: game.OnKeyUp(e.key.keysym.sym); break;
			}
		}

		game.Update(dt);
		game.Render(renderManager);

		DrawFrame(rend.Get(), renderManager);
		renderManager.Clear();
		SDL_Delay(framerate); //<- "Framerate".
	}

	return 0;
}
