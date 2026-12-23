
#include "Player.h"
#include "Position.h"
#include "Exception.h"

Player::Player(Position pos, int goalRow, int playerId){
    position = pos;
    goal = goalRow;
    id = playerId;
}
Position Player::getPosition() const{
    return position;
}
int Player::getGoal() const{
    return goal;
}
int Player::getId() const{
    return id;
}

void Player::movePosition(Position p){
    if (p.x < 0 || p.x >= 9 || p.y < 0 || p.y >= 9){
        throw ExceptionOutOfRange();
    }
    position = p;
}
bool Player::hasReachedGoal() const{
    return position.y == goal;
}

