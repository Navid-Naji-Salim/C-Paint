#define SDL_MAIN_HANDLED
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <SDL2/SDL.h>

#define WIDTH 900
#define HEIGHT 600
#define TARGET_FPS 60
#define START_RADIUS 20
#define COLOR_RECT_SIZE 50

void draw_palette(SDL_Surface *surface, Uint32 *colors, int size)
{
	SDL_Rect color_rect;
	for (int i = 0; i < size; i++)
	{
		color_rect = (struct SDL_Rect) { i * COLOR_RECT_SIZE, 0, COLOR_RECT_SIZE, COLOR_RECT_SIZE };
		SDL_FillRect(surface, &color_rect, colors[i]);
	}
}

void draw_circle(SDL_Surface *surface, int x_center, int y_center, int radius, Uint32 color)
{
	SDL_Rect pixel = { 0, 0, 1, 1 };
	for (int x = x_center - radius; x < x_center + radius; x++)
	{
		for (int y = y_center - radius; y < y_center + radius; y++)
		{
			int distance_from_center = sqrt(pow(x - x_center, 2) + pow(y - y_center, 2));
			if (distance_from_center < radius)
			{
				pixel.x = x;
				pixel.y = y;
				SDL_FillRect(surface, &pixel, color);
			}
		}
	}
}

int main()
{
	bool done = false;
	SDL_Init(SDL_INIT_VIDEO);

	SDL_Window *window = SDL_CreateWindow(
		"C Paint", SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		WIDTH, HEIGHT, 0);

	SDL_Surface* surface = SDL_GetWindowSurface(window);
	Uint32 color_palette[] = { 0xFFFFFF, 0x87CEEB, 0xFF0000, 0x00FF00 };
	Uint32 current_color = color_palette[0];
	bool draw = false;
	int x, y;
	int radius = START_RADIUS;
	float delay_millis = (1.0 / TARGET_FPS) * 1000;
	while (!done)
	{
		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
				case SDL_QUIT:
					done = true;
					break;
				case SDL_MOUSEMOTION:
					x = event.motion.x;
					y = event.motion.y;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.y < COLOR_RECT_SIZE) {
						int index = event.button.x / COLOR_RECT_SIZE;
						if (index < 4) current_color = color_palette[index];
					}
					else {
						draw = true;
						x = event.button.x;
						y = event.button.y;
					}
					break;
				case SDL_MOUSEBUTTONUP:
					draw = false;
					break;
			}
		}
		
		if (draw)
		{
			draw_circle(surface, x, y, radius, current_color);
		}
		draw_palette(surface, color_palette, 4);
		SDL_UpdateWindowSurface(window);
		SDL_Delay(delay_millis);
	}

	return 0;
}