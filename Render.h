#ifndef SDLRENDER_H
#define SDLRENDER_H
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "Board.h"
#include "Position.h"
#include "Wall.h"
#include "FutureBoard.h"

class Render{
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    static const int cellSize = 80;
    static const int offsetX = 0;
    static const int offsetY = 0;
    void drawField(){
        for (int i=0; i<9;i++) {
            for (int j= 0; j<9;j++) {
                SDL_Rect rect = { offsetX + i*cellSize, offsetY + j* cellSize, cellSize, cellSize};
                SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
                SDL_RenderFillRect(renderer, &rect);
                SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
                SDL_RenderDrawRect(renderer, &rect);
            }
        }
    }
    void drawPlayers(const Board& board, bool drawBorder){
        for (int id = 1; id <= 2; id++){
            Position p = board.getPlayer(id).getPosition();
            SDL_Rect rect = {
                offsetX + p.x * cellSize + 20,
                offsetY + (8 - p.y) * cellSize + 20,
                cellSize - 40,
                cellSize - 40
            };
            if (id == 1){
                SDL_SetRenderDrawColor(renderer, 50, 50, 200, 255);
            }
            else{
                SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
            }
            SDL_RenderFillRect(renderer, &rect);
            if (id == board.currentIndex() + 1 && drawBorder) {
                if (id == 1){
                    SDL_SetRenderDrawColor(renderer, 25, 25, 100, 255);
                }
                else{
                    SDL_SetRenderDrawColor(renderer, 100, 25, 25, 255);
                }
                // SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                for (int i = 0; i < 5; i++) {
                    SDL_Rect rect2 = {
                        offsetX + p.x * cellSize + 20 + i,
                        offsetY + (8 - p.y) * cellSize + 20 + i,
                        cellSize - 40 - 2 * i,
                        cellSize - 40 - 2 * i
                    };
                    SDL_RenderDrawRect(renderer, &rect2);
                }
            }
        }
    }
    void drawPlayer(const Board& board, int direction){
        int id = board.currentIndex() + 1;
        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {-1, 1, 0, 0};
        Position p = board.getPlayer(id).getPosition();
        if (id == board.currentIndex() + 1) {
            if (id == 1){
                SDL_SetRenderDrawColor(renderer, 25, 25, 100, 255);
            }
            else{
                SDL_SetRenderDrawColor(renderer, 100, 25, 25, 255);
            }
            // SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            for (int i = 0; i < 5; i++) {
                SDL_Rect rect2 = {
                    offsetX + (p.x + dx[direction]) * cellSize + 20 + i,
                    offsetY + (8 - p.y - dy[direction]) * cellSize + 20 + i,
                    cellSize - 40 - 2 * i,
                    cellSize - 40 - 2 * i
                };
                SDL_RenderDrawRect(renderer, &rect2);
            }
        }
    }
    void drawWalls(const Board& board){
        for (const Wall& w : board.getWalls()){
            Position pos = w.getPosition();
            SDL_Rect rect;
            if (w.getOrientation() == Orientation::Horizontal){
                rect = {
                    offsetX+pos.x*cellSize,
                    offsetY+(7 - pos.y)*cellSize+cellSize-5,
                    cellSize * 2,
                    10
                };
            }
            else{
                rect = {
                    offsetX + pos.x*cellSize+cellSize-5,
                    offsetY+(7 - pos.y)*cellSize,
                    10,
                    cellSize * 2
                };
            }
            SDL_SetRenderDrawColor(renderer, 80, 40, 20, 255);
            SDL_RenderFillRect(renderer, &rect);
        }
    }
    void drawWall(const Board& board, int cursorX, int cursorY, Orientation orientation){
            Position pos = Position(cursorX, cursorY);
            SDL_Rect rect;
            if (orientation == Orientation::Horizontal){
                rect = {
                    offsetX+pos.x*cellSize,
                    offsetY+(7 - pos.y)*cellSize+cellSize-5,
                    cellSize * 2,
                    10
                };
            }
            else{
                rect = {
                    offsetX + pos.x*cellSize+cellSize-5,
                    offsetY+(7 - pos.y)*cellSize,
                    10,
                    cellSize * 2
                };
            }
            if (board.currentIndex() == 0){
                SDL_SetRenderDrawColor(renderer, 25, 25, 100, 255);
            }
            else{
                SDL_SetRenderDrawColor(renderer, 100, 25, 25, 255);
            }
            SDL_RenderFillRect(renderer, &rect);
    }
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
    
    void draw(const Board& board, const FutureBoard& futureBoard){
        SDL_SetRenderDrawColor(renderer, 240, 240, 240, 255);
        SDL_RenderClear(renderer);
        drawField();
        drawPlayers(board, futureBoard.getDirection()==-1);
        drawWalls(board);
        if (futureBoard.getMode() == WALL) {
            drawWall(board, futureBoard.getCursorX(), futureBoard.getCursorY(), futureBoard.getOrientation());
        } else if(futureBoard.getDirection()!=-1) {
            drawPlayer(board, futureBoard.getDirection());
        }
        SDL_RenderPresent(renderer);
    }
};
#endif