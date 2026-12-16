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
            if (p.x < 0 || p.x >= 9 || p.y < 0 || p.y >= 9){
                throw ExceptionOutOfRange();
            }
            position = p;
        }

        bool hasReachedGoal() const{
            return position.y == goal;
        }

};
void Player_test(){
    try{
        Player p(Position(4, 0), 8, 1);
        if (p.getId()!= 1){
            std::cout << "1: ";
            throw ExceptionIncorrectId();
        }
        if (p.getGoal()!= 8){
            std::cout << "2: ";
            throw ExceptionOutOfRange();
        }
        if (!p.getPosition().isEqual(Position(4, 0))){
            std::cout << "3: ";
            throw ExceptionOutOfRange();
        }

        p.movePosition(Position(4, 8));
        if (!p.getPosition().isEqual(Position(4, 8))){
            std::cout << "4: ";
            throw ExceptionOutOfRange();
        }

        if (!p.hasReachedGoal()){
            std::cout << "5: ";
            throw ExceptionOutOfRange();
        }

        p.movePosition(Position(4, 3));
        if (p.hasReachedGoal()){
            std::cout << "6: ";
            throw ExceptionOutOfRange();
        }

        std::cout << "Player: OK" << std::endl;
    }
    catch (const Exception& e){
        std::cout << e.error() << std::endl;
    }
}
#endif