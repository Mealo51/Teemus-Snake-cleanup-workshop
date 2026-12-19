#pragma once
#include <SDL.h>

const auto scr_width = 500;
const auto scr_height = 500;

constexpr auto updates_per_second = 20;
constexpr auto tickrate = 1000 / updates_per_second;
constexpr auto fixed_dt = 1.0 / updates_per_second;

constexpr SDL_Color clear_color{ 0,0,0,255 };
constexpr SDL_Color RED{ 255,0,0,0 };
constexpr SDL_Color GREEN{ 0,255,0,0 };
