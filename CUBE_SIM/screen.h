#pragma once
#include <SDL3/SDL.h>
#include <vector>

#define global_variable static

global_variable int SCREEN_W = 800;
global_variable int SCREEN_H = 800;
global_variable int SCREEN_SCALE = 1;

class Screen
{
	SDL_Event e;
	SDL_Window* window;
	SDL_Renderer* renderer;
	std::vector<SDL_FPoint> points;
public:
	inline Screen()
	{
		SDL_Init(SDL_INIT_VIDEO);
		SDL_CreateWindowAndRenderer("CUBE_SIM", SCREEN_W * SCREEN_SCALE, SCREEN_H * SCREEN_SCALE, 0, &window, &renderer);
		SDL_SetRenderScale(renderer, SCREEN_SCALE, SCREEN_SCALE);
	}

	void inline pixel(float x, float y)
	{
		points.emplace_back(SDL_FPoint{ x, y }); // emplace_back creaza un nou points si il adauga la vector
	}

	void show()
	{
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		//  DE VERIFICAT DACA LUCREAZA ASA!!! SDL_RenderPoints(renderer, points.data(), points.size());
		for(SDL_FPoint& point : points)
		{
			SDL_RenderPoint(renderer, point.x, point.y);
		}

		SDL_RenderPresent(renderer);
		SDL_Delay(50);
	}

	void clear()
	{
		points.clear();
	}

	void input()
	{
		while(SDL_PollEvent(&e))
		{
			if(e.type == SDL_EVENT_QUIT)
			{
				SDL_Quit;
				exit(0);
			}
		}
	}
};

struct connection
{
	int a, b;
};
