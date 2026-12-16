#ifndef SDLRENDER_H
#define SDLRENDER_H
#include <SDL.h>


class Render{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
public:
    Render(){
        SDL_Init(SDL_INIT_VIDEO);
        window = SDL_CreateWindow("Quoridor",SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,720, 720, SDL_WINDOW_SHOWN);
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    }
    ~Render() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};
#endif