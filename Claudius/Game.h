#pragma once

#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"
#include "Constants.h"
#include <random>

struct RenderManager;


class Game
{
	Player playerOne;
	Apple apple;
	std::mt19937 rng{ std::random_device{}() };
	
public:

	Game();
	~Game();
	void Update(double dt);
	void Render(RenderManager& rendererManager);
	void OnKeyDown(SDL_Keycode key);
	void OnKeyUp(SDL_Keycode key);
};