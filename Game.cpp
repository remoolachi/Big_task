#include "Board.h"
#include "Rules.h"
#include "Keyboard.h"
#include "Event.h"
//#include "Render.h"
#include <iostream>

class Game{
    private:
        Board board;
        EventDispatcher<WallEvent> wallDispatcher;
        EventDispatcher<StepEvent> stepDispatcher;
        Keyboard keyboard;
        //Render render;
    public:
        //конструктор
        Game(): keyboard(wallDispatcher, stepDispatcher){
            wallDispatcher.subscribe([this](const WallEvent& e){this->handleWall(e);});
            stepDispatcher.subscribe([this](const StepEvent& e){this->handleStep(e);});
        }

        //постановка стены
        void handleWall(const WallEvent& e){
            Wall wall(e.pos, e.orient);
            int flag = 1;
            while (flag){
                if (!Rules::canPlaceWall(board, wall)){
                    std::cout << "ошибко" << std::endl;
                    flag = 0;
                }

                board.AddWall(wall);
                board.SwitchPlayer();
            }
        }

        //шаг
        void handleStep(const StepEvent& e){
            Position from = board.getCurrentPlayer().getPosition();

            int dx[4] = {0, 0, -1, 1};
            int dy[4] = {1, -1, 0, 0};

            Position to(from.x + dx[e.direction], from.y + dy[e.direction]);
            int flag = 1;
            while (flag){
                if (!Rules::canMove(board, board.getGraph(), board.getCurrentPlayer(), to)){
                    std::cout << "ошибко" << std::endl;
                    flag = 0;
                }

                board.MovePlayer(board.getCurrentPlayer().getId(), to);
                board.SwitchPlayer();
            }
        }

        void run(){
            while (true){
                //render.draw(board);
                int flag = 1;
                while(flag){
                    if (board.getCurrentPlayer().hasReachedGoal()){
                        std::cout << "Игрок " << board.getCurrentPlayer().getId() << "попеда" << std::endl;
                        flag = 0;
                    }

                    keyboard.Dispatch();
                }
            }
        }







};