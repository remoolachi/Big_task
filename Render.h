#ifndef SDLRENDER_H
#define SDLRENDER_H
#include <SDL3/SDL.h>
#include "Board.h"
#include "Wall.h"
#include "FutureBoard.h"

class Render{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    static const int cellSize;
    static const int offsetX;
    static const int offsetY;
    void drawField();
    void drawPlayers(const Board& board, bool drawBorder);
    void drawPlayer(const Board& board, int direction);
    void drawWalls(const Board& board);
    void drawWall(const Board& board, int cursorX, int cursorY, Orientation orientation);
public:
    Render();
    ~Render();
    
    void draw(const Board& board, const FutureBoard& futureBoard);
};
#endif