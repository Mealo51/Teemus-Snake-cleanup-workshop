#pragma once

#include <string>
#include <vector>
#include "SDL.h"
#include "Image.h"

struct Image;
struct Sound;

struct ResourceImpl
{
	ResourceImpl(SDL_Renderer* renderer) : renderer(renderer) {};
	std::vector<std::pair<std::string, SDL_Texture*>> textures;
	SDL_Renderer* renderer;
	SDL_Texture* GetTexture(unsigned int id)
	{
		if (id < textures.size())
			return textures[id].second;
		else
			return nullptr;
	}
};

struct ResourceManager
{
	ResourceManager(ResourceImpl& impl) : impl(impl) {};
	~ResourceManager() {};
	
	bool LoadImageFromFile(Image& image, const std::string &filePath);
	bool LoadSoundFromFile(Sound& sound, const std::string &filePath); // TODO
private:
	ResourceImpl& impl;
};
