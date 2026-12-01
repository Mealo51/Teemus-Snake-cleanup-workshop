#pragma once

#include <SDL.h>
#include "Transform.h"
#include "Rectangle.h"
#include "Constants.h"
#include <array>

struct RenderManager;

struct Player
{
	struct PlayerPart
	{
		Transform trans;
		SDL_Color color;
		Rectangle rect;
	};

	//Static == belongs to the class, not the object of the class.
	static constexpr int player_size = 50;
	std::array<PlayerPart, player_size> parts{};

	Transform trans;
	SDL_Color color;
	Rectangle rect;
	void OnKeyDown(SDL_Keycode key);
	void Initialize();
	void Render(RenderManager& renderManager);				// A reference or pointer doesn't need to be #include, just a forward declare.
	void Update(double dt);
	void ResetPlayer();
	void Grow();

	int size = 10;
	static constexpr float movement_speed = 10.0f;
	static constexpr float starting_x = 300.0f;
	static constexpr float starting_y = 300.0f;

	Vector2 direction{ 0.0f,0.0f };

	std::array<float, player_size> x_array_difference{};
	std::array<float, player_size> y_array_difference{};

	int player_score = 0;
};