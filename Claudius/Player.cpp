#include "Player.h"
#include <cmath>
#include "RenderManager.h"
#include <iostream>
#include <algorithm>
#include <ranges>

void Player::Initialize()
{
	color = GREEN;
	rect.SetBounds(0, 0, size, size);
	trans.SetPosition(starting_x, starting_y);
	player_score = 0;

	for (int i = 0; i < player_size; i++)
	{
		parts[i].color = RED;
		parts[i].rect.SetBounds(0, 0, size, size);
		parts[i].trans.SetPosition(trans.GetX(), trans.GetY());
	}
}

void Player::Render(RenderManager& renderManager)
{
	renderManager.Render(rect, color, trans);

	for (int i = 0; i < player_score; i++)
	{
		renderManager.Render(parts[i].rect, parts[i].color, parts[i].trans);
	}
}

void Player::Update(double dt)
{
	if (player_score > 1)
	{
		std::ranges::for_each(
			std::views::iota(1, player_score) | std::views::reverse,
			[this](int i)
			{
				parts[i].trans.SetPosition(
					parts[i - 1].trans.GetX(),
					parts[i - 1].trans.GetY()
				);
			}
		);
	}

	if (player_score > 0)
	{
		parts[0].trans.SetPosition( trans.GetX(), trans.GetY());
	}

	trans.ChangePosition(direction.x * movement_speed, direction.y * movement_speed);
}

void Player::OnKeyDown(SDL_Keycode key)
{
	if (key == SDLK_LEFT)
	{
		direction = { -1.0f,0.0f };
	}
	else if (key == SDLK_RIGHT)
	{
		direction = { 1.0f,0.0f };
	}
	else if (key == SDLK_UP)
	{
		direction = { 0.0f, -1.0f };
	}
	else if (key == SDLK_DOWN)
	{
		direction = { 0.0f, 1.0f };
	}
}

void Player::ResetPlayer()
{
	player_score = 0;
	direction = { 0.0f,0.0f };

	std::ranges::for_each(parts, 
		[this](auto& part){ part.trans.SetPosition(starting_x, starting_y); });
	trans.SetPosition(starting_x, starting_y);
}

void Player::Grow()
{
	if (player_score >= static_cast<int>(parts.size())) return;

	auto tailX = trans.GetX();
	auto tailY = trans.GetY();

	if (player_score > 0)
	{
		tailX = parts[player_score - 1].trans.GetX();
		tailY = parts[player_score - 1].trans.GetY();
	}

	parts[player_score].trans.SetPosition(tailX, tailY);

	player_score++;

}
