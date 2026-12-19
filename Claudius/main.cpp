#include <SDL.h>
#include "RenderManager.h"
#include "Game.h"
#include "Sprite.h"
#include "Transform.h"
#include "Image.h"
#include "windows.hpp"
#include "windowRenderer.h"
#include "Constants.h"
#include "SDLInit.h"
#include <exception>
#include <iostream>

#undef main

void DrawFrame(SDL_Renderer* renderer, const RenderManager& renderManager)
{
	SDL_SetRenderDrawColor(renderer, 0,0,0,255);
	SDL_RenderClear(renderer);
	for (const auto& entry : renderManager.rectEntries)
	{
		SDL_SetRenderDrawColor(renderer, entry.color.r, entry.color.g, entry.color.b, entry.color.a);
		SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
					   static_cast<int>(entry.trans.position.y),
					   entry.rect.w,
					   entry.rect.h };
		//SDL_RenderDrawRect(renderer, &rect);
		SDL_RenderFillRect(renderer, &rect);
	}
	SDL_RenderPresent(renderer);
}

int main()
{
	try
	{
		SDLI SDLinit(SDL_INIT_VIDEO | SDL_INIT_TIMER);

		auto wind = Windows(scr_width, scr_height);

		auto rend = Renderer(wind);

		bool running = true;
		
		RenderManager renderManager;
		Game game;
		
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
			SDL_Delay(tickrate);
		}

		return 0;
	}
	catch (const std::exception& error)
	{
		std::cerr << "Snake stopped: " << error.what() << '\n';
		return 1;
	}
}
