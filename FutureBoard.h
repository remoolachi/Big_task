#ifndef FUTUREBOARD_H
#define FUTUREBOARD_H

#include "Board.h"
#include "Wall.h"
#include "Rules.h"
#include "Exception.h"
#include <iostream>

class FutureBoard : public Board{
    public:
        //конструктор
        FutureBoard(const Board& original) : Board(original) {}
        //конструктор копирования
        FutureBoard(const FutureBoard& other) : Board(other) {}

        
        void futureWall(const Wall& wall){
            AddWall(wall);
        }
        void futureMove(int playerId, Position newPos){
            MovePlayer(playerId, newPos);
        }

        void futureSwitchPlayer(){
            SwitchPlayer();
        }
};
#endif