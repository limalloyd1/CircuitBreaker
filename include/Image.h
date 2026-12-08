#pragma once
#include <SDL3/SDL.h>
#include <string>

class Image {
	public:
		Image(const std::string &file): ImageSurface(SDL_LoadBMP(file.c_str())) {
			if (!ImageSurface) { 
				std::cout << "Failed to load image " << file << ":\n" < SDL_GetError() << '\n';
			}
		}


		void Render(SDL_Surface* WindowSurface) {
			if (!ImageSurface) return;
			SDL_BlitSurface(ImageSurface, nullptr, DestinationSurface, nullptr);
			
		}

		~Image() {
			if (ImageSurface) {
				SDL_DestroySurface(ImageSurface);
			}
		}

		Image(const Image&) = delete;
		Image& operator=(const Image&) = delete;
	private:
		SDL_Surface* ImageSurface(nullptr);
};










