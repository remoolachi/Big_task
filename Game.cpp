#include "Board.h"
#include "Rules.h"
#include "Keyboard.h"
#include "Event.h"
#include "Render.h"
#include "Exception.h"
#include "FutureBoard.h"
#include <iostream>
#include <SDL.h>

class Game{
private:
    Board board;
    FutureBoard futureBoard;
    EventDispatcher<KeyboardEvent> keyboardDispatcher;
    EventDispatcher<CloseEvent> closeDispatcher;
    Keyboard keyboard;
    Render render;

    bool shouldClose = false;

public:
    //конструктор
    Game(): keyboard(keyboardDispatcher, closeDispatcher), futureBoard(board) {
        closeDispatcher.subscribe([this](const CloseEvent& e){this->shouldClose = true;});
        keyboardDispatcher.subscribe([this](const KeyboardEvent& e){this->onKeyboard(e);});
    }

    void onKeyboard(const KeyboardEvent& e) {
        switch (e.key) {
            case SDLK_w:
                futureBoard.move(UP);
                break;
            case SDLK_s:
                futureBoard.move(DOWN);
                break;
            case SDLK_a:
                futureBoard.move(LEFT);
                break;
            case SDLK_d:
                futureBoard.move(RIGHT);
                break;
            case SDLK_1:
                futureBoard.setMode(MOVE);
                break;
            case SDLK_2:
                futureBoard.setMode(WALL);
                break;
            case SDLK_h:
                futureBoard.setOrientation(Orientation::Horizontal);
                break;
            case SDLK_v:
                futureBoard.setOrientation(Orientation::Vertical);
                break;
            case SDLK_e:
                futureBoard.apply();
                break;
        }
    }
    void run(){
        while (!shouldClose){
            render.draw(board, futureBoard);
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