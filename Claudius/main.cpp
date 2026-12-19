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
#include <chrono>
#include <exception>
#include <print>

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

		using FrameClock = std::chrono::steady_clock;
		constexpr auto updateInterval = std::chrono::milliseconds(tickrate);
		constexpr auto maxCatchUp = updateInterval * 5;
		auto previousFrame = FrameClock::now();
		auto elapsed = FrameClock::duration::zero();
		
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

			const auto now = FrameClock::now();
			elapsed += now - previousFrame;
			previousFrame = now;
			if (elapsed > maxCatchUp)
			{
				elapsed = maxCatchUp;
			}
			while (elapsed >= updateInterval)
			{
				game.Update(fixed_dt);
				elapsed -= updateInterval;
			}

			game.Render(renderManager);

			DrawFrame(rend.Get(), renderManager);
			renderManager.Clear();
		}

		return 0;
	}
	catch (const std::exception& error)
	{
		std::println(stderr,"Snake stopped: {}", error.what());
		return 1;
	}
}
