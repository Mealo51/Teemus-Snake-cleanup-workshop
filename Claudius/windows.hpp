#pragma once
#include <SDL.h>
#include <stdexcept>

struct Windows
{
	Windows(const int w, const int h);
	Windows() = delete;
	~Windows() noexcept;
	Windows(const Windows&) = delete;
	Windows& operator=(const Windows&) = delete;
	Windows(Windows&&) = delete;
	Windows& operator=(Windows&&) = delete;

	SDL_Window* Get() const noexcept;
private:
	SDL_Window* window = nullptr;
};
