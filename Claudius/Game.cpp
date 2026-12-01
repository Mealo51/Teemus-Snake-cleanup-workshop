// 2019-12-05 Teemu Laiho

#include "Game.h"
#include "RenderManager.h"
#include <iostream>

Game::Game()
{
	//Player test, moving two players to collide with each other.
	playerOne.Initialize();
	apple.Initialize(10, 10);
}

Game::~Game()
{
}

void Game::Update(double dt)
{

	playerOne.Update(dt);

	for (int i = 0; i < playerOne.player_score; i++)
	{
		if (playerOne.trans.GetPosition() == playerOne.parts[i].trans.GetPosition())
		{
			playerOne.ResetPlayer();
		}
	}

	if (playerOne.trans.GetX() > scr_width || playerOne.trans.GetX() < 0)
	{
		playerOne.ResetPlayer();
	}

	if (playerOne.trans.GetY() > scr_height || playerOne.trans.GetY() < 0)
	{
		playerOne.ResetPlayer();
	}

	if (playerOne.trans.GetPosition() == apple.trans.GetPosition())
	{
		playerOne.player_score++;
		std::uniform_int_distribution<int> dist(0, 49);
		auto x = dist(rng) * 10;
		auto y = dist(rng) * 10;
		apple.trans.SetPosition(static_cast<float>(x), static_cast<float>(y));
	}
}

void Game::Render(RenderManager& renderManager)
{
	playerOne.Render(renderManager);
	apple.Render(renderManager);
}

void Game::OnKeyDown(SDL_Keycode key)
{
	playerOne.OnKeyDown(key);
}

void Game::OnKeyUp(SDL_Keycode key)
{
}
