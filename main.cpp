#include "Game.h"
#define SDL_MAIN_HANDLED
#include <SDL.h>
int main(int argc, char* argv[]){
    Game g;
    g.run();
    return 0;
}