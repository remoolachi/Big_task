#include "Board.h"
#include "Rules.h"
#include "Keyboard.h"
#include "Event.h"
#include "Render.h"
#include "Exception.h"
#include <iostream>
#include <SDL.h>

class Game{
private:
    Board board;
    EventDispatcher<WallEvent> wallDispatcher;
    EventDispatcher<StepEvent> stepDispatcher;
    Keyboard keyboard;
    Render render;
public:
    //конструктор
    Game(): keyboard(wallDispatcher, stepDispatcher){
        wallDispatcher.subscribe([this](const WallEvent& e){this->handleWall(e);});
        stepDispatcher.subscribe([this](const StepEvent& e){this->handleStep(e);});
        board.AddWall(Wall(Position(4, 4), Orientation::Horizontal));
    }

    //постановка стены
    void handleWall(const WallEvent& e){
        Wall wall(e.pos, e.orient);
        if (!Rules::canPlaceWall(board, wall)){
            throw ExceptionInvalidWall();
        }

        board.AddWall(wall);
        board.SwitchPlayer();
    }

    //шаг
    void handleStep(const StepEvent& e){
        Position from = board.getCurrentPlayer().getPosition();

        int dx[4] = {0, 0, -1, 1};
        int dy[4] = {1, -1, 0, 0};

        Position to(from.x + dx[e.direction], from.y + dy[e.direction]);
        if (!Rules::canMove(board, board.getGraph(), board.getCurrentPlayer(), to)){
            throw ExceptionNoPath();
        }
        board.MovePlayer(board.getCurrentPlayer().getId(), to);
        board.SwitchPlayer();
    }
    void run(){
        while (true){
            render.draw(board);
            if (board.getCurrentPlayer().hasReachedGoal()){
                std::cout << "Player " << board.getCurrentPlayer().getId() << " won" << std::endl;
                return;
            }
            if (board.getPlayer(2).hasReachedGoal()){
                std::cout << "Player 2 won" << std::endl;
                return;
            }
            try {
            keyboard.Dispatch();
            }
            catch (const Exception& e){
                std::cout << "Exception: " << e.error() << std::endl;
            }
            SDL_Delay(16);
        }
    }
};
int main(){
    Game g;
    g.run();
    return 0;
}