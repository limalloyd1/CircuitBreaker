#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <stdint.h>
#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL_mixer.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL2_gfxPrimitives.h>
#include <random>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include "Shader.h"
#include "Mesh.h"
//#include "Image.h"
using namespace std;


typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t ui8;
typedef uint16_t ui16;
typedef uint32_t ui32;
typedef uint64_t ui64;

typedef float f32;
typedef double f64;

// THEME: Cranked to 11 -> add difficulty or speed of gameplay increases over time??
// maybe walls are randomly generated throughout the map each frame (or every other frame) and with a certain toggle you can speed up how often they are generated??


void drawRectangle(SDL_Renderer* renderer, f32 positionX, f32 positionY, int width, int height, bool color);
void drawEllipse(SDL_Renderer* renderer, f32 positionX, f32 positionY);
void drawTexture(SDL_Renderer* renderer, float x, float y, int w, int h, SDL_Texture* tex);

struct Wall { // refactor for randomized logic
	int x;
	int y;

	int xBound_hi;
	int xBound_lo;

	int yBound_hi;
	int yBound_lo;

	Wall(int x, int y) {
		xBound_hi = x + 7;
		xBound_lo = x - 7;

		yBound_hi = y + 7;
		yBound_lo = y - 7;
	}

	int getX() { return x; }
	int getY() { return y; }

	int getX_hi() { return xBound_hi; }
	int getX_lo() { return xBound_lo; }

	int getY_hi() { return yBound_hi; }
	int getY_lo() { return yBound_lo; }
	
	void Draw(SDL_Renderer* r) {
		drawRectangle(r, getX(), getY(), 250, 50, false);
	}

};

struct Flag {	
	SDL_Rect r;
	bool captured;
	int x;
	int y;

	int vx = 1;
	int vy = 1;

	int xBound_hi;
	int xBound_lo;

	int yBound_hi;
	int yBound_lo;

	SDL_Texture *texture;
	SDL_Surface *imageAsset;

	Flag(SDL_Renderer *renderer) {
		x = genCoords(true);
		y = genCoords(false);
		genBounds();
		captured = false;
		
		imageAsset = SDL_LoadBMP("include/assets/bug1.bmp");
		texture = SDL_CreateTextureFromSurface(renderer, imageAsset);
	}

	void flipState() {
		captured = !captured;
		if (captured) {
			x = genCoords(true);
			y = genCoords(false);	
		} else {
			printf("[*] This flag has not been captured\n"); // keep this as a safety net for frame stutters
		}
	}

	int genCoords(bool axis) {
		std::random_device rd;
		std::mt19937 gen(rd());
		// spawn window is uniform so only use one random gen??
		if (axis) { 
			std::uniform_int_distribution<> distr(277, 781 - 45);
			int num = distr(gen);
			x = num;
			return x;
		}
		else { 
			std::uniform_int_distribution<> distr(40, 564 - 45);
			int num = distr(gen);
			y = num;
			return y;
		}
	}

	void Walk() { 
		x += vx;
		y += vy;

		if (x <= 277)        { x = 277; vx = abs(vx); }
		if (x >= 781 - 45) { x = 781 - 45; vx = -abs(vx); }
		if (y <= 40)        { y = 40; vy = abs(vy); }
		if (y >= 564 - 45) { y = 564 - 45; vy = -abs(vy); }
	}

	void Draw(SDL_Renderer *renderer) {
		SDL_Rect r = {x, y, 45, 45};
		genBounds();
		SDL_RenderCopy(renderer, texture, NULL, &r);
		Walk();	
		
		// drawRectangle(renderer, x, y, 25, 25, true);
	}

	SDL_Texture* getTexture() {
		return texture;
	}

	SDL_Rect* getBox() {
		return &r;
	}
	
	int getX() {
		return x;
	}

	int getY() {
		return y;
	}

	void genBounds() {
		int centerX = x + 45 / 2;
		int centerY = y + 45 / 2;

		xBound_lo = centerX - 20;
		xBound_hi = centerX + 20;

		yBound_lo = centerY - 20;
		yBound_hi = centerY + 20;
	}

	bool checkXBounds() {
		return x >= 277 && x <= 564;
	}

	bool checkYBounds() {
		return y >= 40 && y <= 564;
	}

	int getXBounds(bool state) {
		if (state) {
			return xBound_hi;
		} else {
			return xBound_lo;
		}
	}

	int getYBounds(bool state) {
		if (state) {
			return yBound_hi;
		} else  {
			return yBound_lo;
		}
	}

	void cleanup() {
		SDL_DestroyTexture(texture);
	}
};

static int genCoord(bool axis);



int main(int argc, char* const argv[]){
	printf("Starting Main...\n");

	int winW = 800;
	int winH = 600;

	// SDL_Init(SDL_INIT_EVERYTHING);
	if (SDL_Init(SDL_INIT_VIDEO) != 0){
		printf("An error occured when opening window\n");
		return 1;
	}
	if (SDL_Init(SDL_INIT_AUDIO) != 0) {
		printf("An error occured when starting up the audio\n");
		return 1;
	}
	
	Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
	Mix_Music* music{Mix_LoadMUS("include/assets/groundwater.mp3")};
	if (!music) {
		printf("An error occured when loading the music asset");
		return 1;
	}

	Mix_PlayMusic(music, -1);
	std::vector<SDL_Texture*> extras(3);
	// window created here -> img assets loaded here 
	SDL_Window *window = SDL_CreateWindow("Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, winW, winH, 0);
	SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);	
	
	// textures load here
	SDL_Surface *image = SDL_LoadBMP("include/assets/circuitParallax.bmp");
	SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, image);
	extras[0] = texture;

	SDL_Surface *level = SDL_LoadBMP("include/assets/circuitBreaker.bmp");
	SDL_SetColorKey(level, SDL_TRUE, SDL_MapRGB(level->format, 0, 0, 0));
	SDL_Texture *lvlTex = SDL_CreateTextureFromSurface(renderer, level);
	extras[1] = lvlTex;

	SDL_Surface *score = SDL_LoadBMP("include/assets/score.bmp");
	SDL_Texture *scoreTex = SDL_CreateTextureFromSurface(renderer, score);
	extras[2] = scoreTex;

	SDL_Surface *icon = SDL_LoadBMP("include/assets/desu_icon.bmp");	
	SDL_Texture *icon_text = SDL_CreateTextureFromSurface(renderer, icon);
	extras.push_back(icon_text);

	SDL_Surface *menu = SDL_LoadBMP("include/assets/menu_screen.bmp");
	SDL_Texture *menu_text = SDL_CreateTextureFromSurface(renderer, menu);
	extras.push_back(menu_text);

	SDL_Surface *ui_box = SDL_LoadBMP("include/assets/UI_box.bmp");
	SDL_Texture *ui_text = SDL_CreateTextureFromSurface(renderer, ui_box);
	extras.push_back(ui_text);

	SDL_Surface *reticle = SDL_LoadBMP("include/assets/reticle.bmp");
	SDL_Texture *reticle_text = SDL_CreateTextureFromSurface(renderer, reticle);
	extras.push_back(reticle_text);

	SDL_Surface *logo = SDL_LoadBMP("include/assets/CBlogo.bmp");
	SDL_Texture *logo_text = SDL_CreateTextureFromSurface(renderer, logo);
	extras.push_back(logo_text);

	SDL_Rect menuSq = { 55, 300, 200, 250 };

	//gif loading 
	IMG_Animation* anim = IMG_LoadAnimation("include/assets/desu_chamber.gif");
	if (!anim) { std::cerr << "Failed to load GIF: " << IMG_GetError() <<'\n'; return 1; }

	std::vector<SDL_Texture*> textures(anim->count);
	std::vector<int> delays(anim->count);

	for (int i = 0; i < anim->count; ++i) {
		textures[i] = SDL_CreateTextureFromSurface(renderer, anim->frames[i]);

		delays[i] = (anim->delays[i] > 0) ? anim->delays[i] : 100;
	}

	SDL_Rect gifRect = { 65, 100, 185, 185 };
	IMG_FreeAnimation(anim);

	SDL_Rect borderBox = { -5, 35, 320, 310 };
	SDL_Rect logoBox = { 100, 230, 105, 100 };
	// base UI rect
	// SDL_Rect ui_rect = { 65, 65, 200, 250 };

	// parallax logic -> TODO: spawn in second image in parallax to get effect 
	SDL_Rect bg;
	bg.x = 0;
	bg.y = 0;
	bg.w = winW;
	bg.h = winH;
	
	SDL_Rect bg2;
	bg2.x = -799;
	bg2.y = 0;
	bg2.w = winW;
	bg2.h = winH;
	
	float playerX = winW / 2;
	float playerY = winH / 2;	

	// example flag gen
	Flag flag(renderer);
	flag.genCoords(true);
	flag.genCoords(false);
	flag.genBounds();

		
	// TODO: generate multiple flags and store texures for disposal later
	std::vector<Flag> flags;
	for (int i = 0; i <= 5; i++) {
		Flag f(renderer);
		flags.push_back(f);	
	}

	for (Flag flag : flags) {
		flag.genCoords(true);
		flag.genCoords(false);
		flag.genBounds();
	}

	bool state = true;
	int fc = 0;
	int frame = 0;
	int count = 0; 
	bool scoreState = false;
	SDL_Event event;
	Uint32 lastFrameTime = SDL_GetTicks();

	while (state){
		while (SDL_PollEvent(&event)){
			if (event.type == SDL_QUIT){
				state = false;
			}	
	
			if (event.key.keysym.sym ==  SDLK_ESCAPE){
					state = false;
			}		
			// spacebar as attack??
			// how to monitor collisions in the space -> walls as struct??

		}
		
		const Uint8* keys = SDL_GetKeyboardState(NULL);
			// TODO: fix stutters -> multiple inputs at once -> set event handling as its own seperate loop 
		if (keys[SDL_SCANCODE_W]) {
			playerY -= 5.0f;
		}	
		if (keys[SDL_SCANCODE_S]) {
			playerY += 5.0f;
		}
		if (keys[SDL_SCANCODE_A]) {
			playerX -= 5.0f;
		}
		if (keys[SDL_SCANCODE_D]) {
			playerX += 5.0f;
		}
		// set bg -> bg img loaded here
		
		bg.x += 2;
		bg2.x += 2;
		if (bg.x > 799) { bg.x = -799; }
		if (bg2.x > 799) { bg2.x = -799; }	

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);
		SDL_RenderCopy(renderer, texture, NULL, &bg);
		SDL_RenderCopy(renderer, texture, NULL, &bg2);
		// SDL_RenderCopy(renderer, NULL, NULL, &ui_rect);
		SDL_RenderCopy(renderer, lvlTex, NULL, NULL);

		// player rect made here
		// drawRectangle(renderer, playerX, playerY, 50, 50, false);	
		SDL_Rect player = { playerX, playerY, 100, 100 };
		SDL_RenderCopy(renderer, reticle_text, NULL, &player);

		// white ui box drawn here
		// drawRectangle(renderer, 55, 300, 200, 250, false);
		SDL_RenderCopy(renderer, menu_text, NULL, &menuSq);
		
		int wallX = genCoord(true);
		int wallY = genCoord(false);
			
		// text based maps?? -> TODO: figure out map gen pipeline -> random gen??
		// drawRectangle(renderer, wallX, wallY, 200, 50, false);
		// drawRectangle(renderer, wallY, wallX, 50, 250, false);
		// get bounding boxes of walls
		Uint32 now = SDL_GetTicks();
		if (now - lastFrameTime >= static_cast<Uint32>(delays[frame])) {
			frame = (frame + 1) % textures.size();
			lastFrameTime = now;
		}
		SDL_RenderCopy(renderer, textures[frame], nullptr, &gifRect);
		SDL_RenderCopy(renderer, ui_text, NULL,&borderBox);
		SDL_RenderCopy(renderer, logo_text, NULL, &logoBox);	
		// gen flag in random position 	
		// drawRectangle(renderer, random1, random2, 25, 25, true);	
		// New draw function doesnt work??
		for (Flag& flag : flags) {
			flag.Draw(renderer);
		}
		
		// flag2.Draw(renderer);
		
		int aimX = player.x + player.w / 2;
		int aimY = player.y + player.h / 2; 
		// rework collision logic -> Basic SDL2 example here
		// SDL_bool hasCollision = SDL_HasIntersection(&player, flag.getBox());
		for (Flag& flag : flags) {
			if (aimX <= flag.getXBounds(true) && aimX >= flag.getXBounds(false)) {
				if (aimY <= flag.getYBounds(true) && aimY >= flag.getYBounds(false)){
					// you win!
					printf("You scored!\n");
					// gen new flag coordinates
					scoreState = true;
					count++;
					flag.flipState();
					
					printf("[!] Score: %d\n", count);
					if (count >= 5) { 
						printf("You won!\n");
						flag.flipState();
						// state = false; 
					}
				}	
			}
		}	

		if (scoreState) {
			SDL_RenderCopy(renderer, scoreTex, NULL, NULL); // let it hang for a bit
			fc++;
			if (fc > 10) scoreState = false;
		}	

		drawTexture(renderer, 75, 20, 160, 160, icon_text);
		SDL_RenderPresent(renderer);
		// render present starts here -> add image here
		// bg.Render(renderer);
		
		SDL_Delay(16);	

	}

	for (SDL_Texture* tex : textures) {
		SDL_DestroyTexture(tex);
	}

	for (SDL_Texture* t : extras) {
		SDL_DestroyTexture(t);
	}

	for (Flag f : flags) {
		f.cleanup();
	}
	Mix_FreeMusic(music);
	Mix_CloseAudio();
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	IMG_Quit();
	SDL_Quit();
	
	// SDL_Delay(3000);
	return 0;
}

void drawEllipse(SDL_Renderer* renderer, f32 positionX, f32 positionY)
{
	// Set drawing color
	SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
	
	// Drawing Ellipses 
	filledEllipseRGBA(renderer, (int)positionX, (int)positionY, 25, 25, 255, 255, 255, 255);
}

void drawRectangle(SDL_Renderer* renderer, f32 positionX, f32 positionY, int width, int height, bool color)
{
	// Set rect color
	if (color) {
		SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
	} else {
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	}
	

	// Drawing Shapes 
	// Set Positions and dimensions
	SDL_Rect fillRect = { positionX, positionY, width, height }; // x y width height
	
	// Render Rectangle through Renderer
	SDL_RenderFillRect(renderer, &fillRect);
}




void drawTexture(SDL_Renderer* renderer, float x, float y, int w, int h, SDL_Texture* tex) {
	// TODO: Fix image creation so textures arent created every iteration -> helper method for loading textures?
	SDL_Rect shape = {x, y, w, h};
	
	SDL_RenderCopy(renderer, tex, NULL, &shape);
}

static int genCoord(bool axis) {	
		std::random_device rd;
		std::mt19937 gen(rd());
		// window is uniform so only use one random gen??
		if (axis) { 
			std::uniform_int_distribution<> distr(0, 800);
			int num = distr(gen);
			int r = num % 5;
			num -= r;
			return num;
		}
		else { 
			std::uniform_int_distribution<> distr(0, 600);
			int num = distr(gen);
			int r = num % 5;
			num -= r;
			return num;
		}
		
		return 0;
}



