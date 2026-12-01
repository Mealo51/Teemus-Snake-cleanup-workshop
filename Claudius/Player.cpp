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
	x_array_difference[0] = trans.GetX() - parts[0].trans.GetX();
	y_array_difference[0] = trans.GetY() - parts[0].trans.GetY();

	for (int i = 1; i < (player_size - 1); i++)
	{
		x_array_difference[i] = parts[i].trans.GetX() - parts[i + 1].trans.GetX();
		y_array_difference[i] = parts[i].trans.GetY() - parts[i + 1].trans.GetY();
	}

	for (int i = player_score - 1; i > 0; i--)
	{
		parts[i].trans.SetPosition(
			parts[i - 1].trans.GetX(),
			parts[i - 1].trans.GetY()
		);
	}

	if (player_score > 0)
	{
		parts[0].trans.SetPosition(
			trans.GetX(),
			trans.GetY()
		);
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

	trans.SetPosition(starting_x, starting_y);
}