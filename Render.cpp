#include "Render.h"
#include "Position.h"

const int Render::cellSize = 80;
const int Render::offsetX = 0;
const int Render::offsetY = 0;
void Render::drawField(){
    for (int i=0; i<9;i++) {
        for (int j= 0; j<9;j++) {
            SDL_FRect rect = { (float)offsetX + i*cellSize, (float)offsetY + j* cellSize, (float)cellSize, (float)cellSize};
            SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
            SDL_RenderFillRect(renderer, &rect);
            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
            SDL_RenderRect(renderer, &rect);
        }
    }
}
void Render::drawPlayers(const Board& board, bool drawBorder){
    for (int id = 1; id <= 2; id++){
        Position p = board.getPlayer(id).getPosition();
        SDL_FRect rect = {
            (float)offsetX + p.x * cellSize + 20,
            (float)offsetY + (8 - p.y) * cellSize + 20,
            (float)cellSize - 40,
            (float)cellSize - 40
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
                SDL_FRect rect2 = {
                    (float)offsetX + p.x * cellSize + 20 + i,
                    (float)offsetY + (8 - p.y) * cellSize + 20 + i,
                    (float)cellSize - 40 - 2 * i,
                    (float)cellSize - 40 - 2 * i
                };
                SDL_RenderRect(renderer, &rect2);
            }
        }
    }
}
void Render::drawPlayer(const Board& board, int direction){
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
            SDL_FRect rect2 = {
                (float)offsetX + (p.x + dx[direction]) * cellSize + 20 + i,
                (float)offsetY + (8 - p.y - dy[direction]) * cellSize + 20 + i,
                (float)cellSize - 40 - 2 * i,
                (float)cellSize - 40 - 2 * i
            };
            SDL_RenderRect(renderer, &rect2);
        }
    }
}
void Render::drawWalls(const Board& board){
    for (const Wall& w : board.getWalls()){
        Position pos = w.getPosition();
        SDL_FRect rect;
        if (w.getOrientation() == Orientation::Horizontal){
            rect = {
                (float)offsetX+pos.x*cellSize,
                (float)offsetY+(7 - pos.y)*cellSize+cellSize-5,
                (float)cellSize * 2,
                (float)10
            };
        }
        else{
            rect = {
                (float)offsetX + pos.x*cellSize+cellSize-5,
                (float)offsetY+(7 - pos.y)*cellSize,
                (float)10,
                (float)cellSize * 2
            };
        }
        SDL_SetRenderDrawColor(renderer, 80, 40, 20, 255);
        SDL_RenderFillRect(renderer, &rect);
    }
}
void Render::drawWall(const Board& board, int cursorX, int cursorY, Orientation orientation){
        Position pos = Position(cursorX, cursorY);
        SDL_FRect rect;
        if (orientation == Orientation::Horizontal){
            rect = {
                (float)offsetX+pos.x*cellSize,
                (float)offsetY+(7 - pos.y)*cellSize+cellSize-5,
                (float)cellSize * 2,
                (float)10
            };
        }
        else{
            rect = {
                (float)offsetX + pos.x*cellSize+cellSize-5,
                (float)offsetY+(7 - pos.y)*cellSize,
                (float)10,
                (float)cellSize * 2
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

Render::Render(){
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Quoridor",720, 720, 0);
    renderer = SDL_CreateRenderer(window, nullptr);
}
Render::~Render() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Render::draw(const Board& board, const FutureBoard& futureBoard){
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
