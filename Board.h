#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Position.h"
#include "Player.h"
#include "Wall.h"
#include "Exception.h"
#include "Graph.h"
#include <iostream>
class Board {
    private:
        static const int SIZE = 9; //размер борда

        Player players[2];
        Graph graph;
        std::vector<Wall> walls;
        int currentPlayer;

    public:
        //конструктор
        Board(): players{ Player(Position(4, 8), 0, 1), Player(Position(4, 0), 8, 2) },
                 currentPlayer(0){}

        void initialize();

        Player& getPlayer(int playerId){
            for (int i = 0; i < 2; i++){
                if (players[i].getId() == playerId){
                    return players[i];
                }
            }
            throw ExceptionIncorrectId();
        };
        const Player& getPlayer(int playerId) const{
            for (int i = 0; i < 2; i++){
                if (players[i].getId() == playerId){
                    return players[i];
                }
            }
            throw ExceptionIncorrectId();
        };


        Graph& getGraph(){
            return graph;
        };
        const Graph& getGraph() const{
            return graph;
        };


        std::vector<Wall>& getWalls(){
            return walls;
        };
        const std::vector<Wall>& getWalls() const{
            return walls;
        };


        Player& getCurrentPlayer(){
            return players[currentPlayer];
        }
        const Player& getCurrentPlayer() const{
            return players[currentPlayer];
        }

        int currentIndex() const{
            return currentPlayer;
        }

        void AddWall(const Wall& wall){
            Position pos = wall.getPosition();
            if (pos.x < 0 || pos.x >= SIZE || pos.y<0 || pos.y>= SIZE){
                throw ExceptionOutOfRange();
            }
            if (pos.x+1 >= SIZE || pos.y+1 >= SIZE){
                throw ExceptionOutOfRange();
            }
            graph.applyWall(wall);
            walls.push_back(wall);
        };


        void SwitchPlayer(){
            currentPlayer = 1 - currentPlayer;
        }

        void MovePlayer(int playerId, Position newPosition){
            if (newPosition.x < 0 || newPosition.x >= SIZE ||
                newPosition.y < 0 || newPosition.y >= SIZE){
                throw ExceptionOutOfRange();
            }
            Player& p = getPlayer(playerId);
            Position from = p.getPosition();

            if(!from.isNeighbor(newPosition)){
                throw ExceptionNotNeighbor();
            }
            if (!graph.hasEdge(from, newPosition)){
                throw ExceptionNoPath();
            }

            const Player* other =getPlayerAtSquare(newPosition);
            if(other!=nullptr && other->getId()!=playerId){
                int dx =newPosition.x -from.x;
                int dy=newPosition.y - from.y;
                Position jump(newPosition.x + dx,newPosition.y+dy);
                if (jump.x<0 || jump.x>=9 || jump.y<0 || jump.y >=9){
                    throw ExceptionOutOfRange();
                }
                if(getPlayerAtSquare(jump)!=nullptr){
                    throw ExceptionOutOfRange();
                }
                if(!graph.hasEdge(newPosition,jump)){
                    throw ExceptionWallCollision();
                }
                p.movePosition(jump);
                return;
            }
            p.movePosition(newPosition);

        };

        bool GetWall(Position from, Position to) const{
            if (from.x < 0 || from.x >= SIZE || from.y < 0 || from.y >= SIZE ||
                to.x < 0 || to.x >= SIZE || to.y < 0 || to.y >= SIZE) {
                throw ExceptionOutOfRange();
            }
            return !graph.hasEdge(from, to);
        };


        //проверка есть ли огрок на клетке
        const Player* getPlayerAtSquare(Position pos) const{
            int flag = 0;
            int index = 0;
            for (int i = 0; i < 2 && flag == 0; i++){
                if (players[i].getPosition().isEqual(pos)){
                    index = i;
                    flag = 1;
                }
            }
            if (flag == 1){
                return &players[index];
            }
            return nullptr;
        }
};
void Board_test(){
    try{
        Board b;
//getPlayer
        if (b.getPlayer(1).getId()!= 1) {
            std::cout << "1: ";
            throw ExceptionIncorrectId();
        }
        if (b.getPlayer(2).getId()!= 2) {
            std::cout << "2: ";
            throw ExceptionIncorrectId();
        }
        const Player* p = b.getPlayerAtSquare(Position(4, 0));
        if (p == nullptr || p->getId() != 1){
            std::cout << "3: ";
            throw ExceptionOutOfRange();
        }
        if (b.getPlayerAtSquare(Position(0, 0))!= nullptr){
            std::cout << "4: ";
            throw ExceptionOutOfRange();
        }

        //до стен проход есть, стены нет
        if (b.GetWall(Position(4, 0), Position(4, 1))){
            throw ExceptionNoPath();
        }
        Wall w(Position(0, 0), Orientation::Horizontal);
        b.AddWall(w);
        if (b.getWalls().size()!= 1){
            throw ExceptionInvalidWall();
        }
        if (!b.GetWall(Position(0, 0), Position(0, 1))){
            throw ExceptionWallCollision();
        }

        //за границей -- должно бросить ExceptionOutOfRange
        bool thrown = false;
        try{
            Wall bad(Position(9, 0), Orientation::Horizontal);
            b.AddWall(bad);
        }
        catch (const ExceptionOutOfRange&){
            thrown = true;
        }
        if (!thrown){
            std::cout << "5: ";
            throw ExceptionOutOfRange();
        }

//SwitchPlayer
        int before = b.currentIndex();
        b.SwitchPlayer();
        if (b.currentIndex() == before){
            std::cout << "6: ";
            throw ExceptionOutOfRange();
        }

//MovePlayer
        b.MovePlayer(1, Position(4, 1));
        if (!b.getPlayer(1).getPosition().isEqual(Position(4, 1))) {
            std::cout << "7: ";
            throw ExceptionOutOfRange();
        }
        thrown = false;
        try{
            b.MovePlayer(1, Position(-1, 0));
        }
        catch (const ExceptionOutOfRange&){
            thrown = true;
        }
        if (!thrown){
            std::cout << "8: ";
            throw ExceptionOutOfRange();
        }

//getPlayer с неверным id
        thrown = false;
        try{
            b.getPlayer(3);
        }
        catch (const ExceptionIncorrectId&){
            thrown = true;
        }
        if (!thrown) {
            std::cout << "9: ";
            throw ExceptionOutOfRange();
        }

        std::cout << "Board: OK" << std::endl;
    }
    catch (const Exception& e) {
        std::cout << e.error() << std::endl;
    }
}


#endif
