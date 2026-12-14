#ifndef FUTUREBOARD_H
#define FUTUREBOARD_H

#include "Board.h"
#include "Wall.h"
#include "Rules.h"
#include "Exception.h"
#include <iostream>

class FutureBoard : public Board{
    private:
        Board board;
    public:
        //конструктор
        FutureBoard(const Board& original) : board(original) {}
        //конструктор копирования
        FutureBoard(const FutureBoard& other) : board(other.board) {}

        const Board& getBoard() const{
            return board;
        }
        Graph& getGraph(){
            return board.getGraph();
        }
        const Graph& getGraph() const{
            return board.getGraph();
        }
        Player& getPlayer(int id){
            return board.getPlayer(id);
        }
        const Player& getPlayer(int id) const{
            return board.getPlayer(id);
        }


        void futureWall(const Wall& wall){
            board.AddWall(wall);
        }
        void futureMove(int playerId, Position newPos){
            board.MovePlayer(playerId, newPos);
        }

        void futureSwitchPlayer(){
            board.SwitchPlayer();
        }
};
#endif