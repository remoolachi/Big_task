#ifndef SDLRENDER_H
#define SDLRENDER_H
#include <SDL3/SDL.h>


class Render{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
public:
    Render(){
        SDL_Init(SDL_INIT_VIDEO);
        window = SDL_CreateWindow("Quoridor",720, 720, 0);
        renderer = SDL_CreateRenderer(window, nullptr);
    }
    ~Render() {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
};
#endif