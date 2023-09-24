// FlappyBirdRedo2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#undef main
#include <SDL.h>
#include <iostream>
#include <vector>
#include "bird.h"
#include <thread>



// Game constants

const int PIPE_GAP = 200;
const static int SCREEN_HEIGHT = 480;
const static int SCREEN_WIDTH = 640;


// void renderPipes(SDL_Renderer* gameRenderer, std::vector<Pipe>& pipes, SDL)


int main(int argc, char* args[]) 
{

	// Create the window
	SDL_Window* window = SDL_CreateWindow("FlappyBird", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE);


	// Create the renderer
	SDL_Renderer* gameRenderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

	// Set the color to draw rectangles
	SDL_SetRenderDrawColor(gameRenderer, 0xFF, 0xFF, 0xFF, 0xFF);

	// Load in the bird textures
	SDL_Surface* birdSurface = SDL_LoadBMP("wingUp.bmp");
	SDL_Surface* birdSurface2 = SDL_LoadBMP("wingDown.bmp");

	// Load in the pipe texture
	SDL_Surface* pipeSurface = SDL_LoadBMP("pipe_Up.bmp");
	
	// Create the bird textures
	SDL_Texture* wingUpTexture = SDL_CreateTextureFromSurface(gameRenderer, birdSurface);
	SDL_Texture* wingDownTexture = SDL_CreateTextureFromSurface(gameRenderer, birdSurface2);


	// Create the pipe textures
	SDL_Texture* pipeTexture = SDL_CreateTextureFromSurface(gameRenderer, pipeSurface);


	// Check if the textures have loaded
	if (wingUpTexture == NULL) {
		std::cout << "wingUpTexture not loaded" << std::endl;
	}

	else {
		std::cout << "wingDownTexture has not loaded" << std::endl;
	}

	if (wingDownTexture == NULL) {
		std::cout << "wingDownTexture has not loaded" << std::endl;
	}
	else {
		std::cout << "wingDownTexture loaded" << std::endl;
	}


	// Needed conditons and additional variables go here
	SDL_Event event;
	bool gameActive = true;
	bool birdActive = true;
	const int GRAVITY_INTERVAL_MS = 16; // Gravity update interval in milliseconds


	// Create an instance of the bird
	Bird* Flappy = new Bird(50.0, 70.00, 2.8, 2.05);


	// Start of the game loop 

	while (gameActive) {

		// Event handler
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT)
			{
				bool quit = true;
			}
			else if (event.type == SDL_KEYDOWN) {
				if (event.key.keysym.sym == SDLK_SPACE) {
					Flappy->jump();
				}
			}
		}


		// Clear the renderer
		SDL_RenderClear(gameRenderer);


		// Update the screen with any rendereing performed
		SDL_RenderPresent(gameRenderer);

		// Give time to the CPU
		std::this_thread::sleep_for(std::chrono::milliseconds(10));

	}

	Flappy->StopTimer();
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;


  
}
