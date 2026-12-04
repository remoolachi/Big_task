#ifndef PLAYER_H
#define PLAYER_H

#include "Position.h"
#include "Exception.h"
#include <iostream>

class Player{
    private:
        int id;
        Position position;
        int goal; //номер строки
    public:
        Player(Position pos, int goalRow, int playerId){
            position = pos;
            goal = goalRow;
            id = playerId;
        }

        Position getPosition() const{
            return position;
        }
        int getGoal() const{
            return goal;
        }
        int getId() const{
            return id;
        }

        //перемещение игрока и проверка достижения цели
        void movePosition(Position p){
            position = p;
        }

        bool hasReachedGoal() const{
            return position.y == goal;
        }

};
#endif