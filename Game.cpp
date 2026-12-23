#include "Game.h"

#include "Rules.h"
#include "Exception.h"
#include <iostream>
#include <SDL3/SDL.h>



Game::Game(): keyboard(keyboardDispatcher, closeDispatcher), futureBoard(board),bot(botStepDispatcher, botWallDispatcher){
    closeDispatcher.subscribe([this](const CloseEvent& e){this->shouldClose = true;});
    keyboardDispatcher.subscribe([this](const KeyboardEvent& e){this->onKeyboard(e);});
    botStepDispatcher.subscribe([this](const StepEvent& e){ this->futureBoard.handleStep(e); });
    botWallDispatcher.subscribe([this](const WallEvent& e){ this->futureBoard.handleWall(e); });
}

void Game::onKeyboard(const KeyboardEvent& e){
    if (board.getCurrentPlayer().getId() == 2){
        return;
    }
    switch (e.key) {
        case SDLK_W:
            futureBoard.move(UP);
            break;
        case SDLK_S:
            futureBoard.move(DOWN);
            break;
        case SDLK_A:
            futureBoard.move(LEFT);
            break;
        case SDLK_D:
            futureBoard.move(RIGHT);
            break;
        case SDLK_1:
            futureBoard.setMode(MOVE);
            break;
        case SDLK_2:
            futureBoard.setMode(WALL);
            break;
        case SDLK_H:
            futureBoard.setOrientation(Orientation::Horizontal);
            break;
        case SDLK_V:
            futureBoard.setOrientation(Orientation::Vertical);
            break;
        case SDLK_E:
            futureBoard.apply();
            break;
    }
}
void Game::run(){
    while (!shouldClose){
        render.draw(board, futureBoard);
        if (board.getPlayer(1).hasReachedGoal()){
            std::cout << "Player 1 won" << std::endl;
            return;
        }
        if (board.getPlayer(2).hasReachedGoal()){
            std::cout << "Player 2 won" << std::endl;
            return;
        }
        try{
            if (board.getCurrentPlayer().getId() == 2){
                SDL_Delay(300);
                bot.chooseAction(board);
            }
            else{
                keyboard.Dispatch();
            }
        }
        catch (const Exception& e){
            std::cout << "Exception: " << e.error() << std::endl;
        }
        SDL_Delay(16);
    }
}

