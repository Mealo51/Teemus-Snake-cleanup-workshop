#pragma once

#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"
#include "Constants.h"

struct RenderManager;


class Game
{
	Player playerOne;
	Apple apple;

public:

	Game();
	~Game();
	void Update(double dt);
	void Render(RenderManager& rendererManager);
	void OnKeyDown(SDL_Keycode key);
	void OnKeyUp(SDL_Keycode key);
};