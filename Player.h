#ifndef PLAYER_H
#define PLAYER_H
#include "Position.h"
#include "Exception.h"

class Player{
    private:
        int id;
        Position position;
        int goal;
    public:
        Player(Position pos, int goalRow, int playerId);

        Position getPosition() const;
        int getGoal() const;
        int getId() const;

        void movePosition(Position p);

        bool hasReachedGoal() const;
};

#endif