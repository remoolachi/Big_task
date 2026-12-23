#include "Board.h"
#include "Exception.h"

Board::Board(): players{ Player(Position(4, 0), 8, 1), Player(Position(4, 8), 0, 2) },
            currentPlayer(0){}

Player& Board::getPlayer(int playerId){
    for (int i = 0; i < 2; i++){
        if (players[i].getId() == playerId){
            return players[i];
        }
    }
    throw ExceptionIncorrectId();

}
const Player& Board::getPlayer(int playerId) const{
    for (int i = 0; i < 2; i++){
        if (players[i].getId() == playerId){
            return players[i];
        }
    }
    throw ExceptionIncorrectId();
}

Graph& Board::getGraph(){
    return graph;
}
const Graph& Board::getGraph() const{
    return graph;
}


std::vector<Wall>& Board::getWalls(){
    return walls;
}
const std::vector<Wall>& Board::getWalls() const{
    return walls;
}


Player& Board::getCurrentPlayer(){
    return players[currentPlayer];
}
const Player& Board::getCurrentPlayer() const{
    return players[currentPlayer];
}

int Board::currentIndex() const{
    return currentPlayer;
}

void Board::AddWall(const Wall& wall){
    Position pos = wall.getPosition();
    if (pos.x < 0 || pos.x >= SIZE || pos.y<0 || pos.y>= SIZE){
        throw ExceptionOutOfRange();
    }
    if (pos.x+1 >= SIZE || pos.y+1 >= SIZE){
        throw ExceptionOutOfRange();
    }
    graph.applyWall(wall);
    walls.push_back(wall);
}

void Board::SwitchPlayer(){
    currentPlayer = 1 - currentPlayer;
}

void Board::MovePlayer(int playerId, Position newPosition){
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

}

bool Board::GetWall(Position from, Position to) const{
    if (from.x < 0 || from.x >= SIZE || from.y < 0 || from.y >= SIZE ||
        to.x < 0 || to.x >= SIZE || to.y < 0 || to.y >= SIZE) {
        throw ExceptionOutOfRange();
    }
    return !graph.hasEdge(from, to);
}

const Player* Board::getPlayerAtSquare(Position pos) const{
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


