#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Position.h"
#include "Player.h"
#include "Wall.h"
#include "Exception.h"
#include "Graph.h"

class Board {
    private:
        static const int SIZE = 9; //размер борда

        Player players[2];
        Graph graph;
        std::vector<Wall> walls;
        int currentPlayer;

    public:
        //конструктор
        Board(): players{ Player(Position(4, 0), 8, 1), Player(Position(4, 8), 0, 2) },
                 currentPlayer(0){}

        void initialize();

        Player& getPlayer(int playerId){
            for (int i = 0; i < 2; i++){
                if (players[i].getId() == playerId){
                    return players[i];
                }
            }
        };
        const Player& getPlayer(int playerId) const{
            for (int i = 0; i < 2; i++){
                if (players[i].getId() == playerId){
                    return players[i];
                }
            }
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
            graph.applyWall(wall);
            walls.push_back(wall);
        };


        void SwitchPlayer(){
            currentPlayer = 1 - currentPlayer;
        }

        void MovePlayer(int playerId, Position newPosition){
            getPlayer(playerId).movePosition(newPosition);
        };

        bool GetWall(Position from, Position to) const{
            return graph.hasEdge(from, to);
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


#endif
