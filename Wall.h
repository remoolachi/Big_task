#include "Position.h"

enum class Orientation{
    Horizontal,
    Vertical
};

class Wall{
    private:

        Position position;
        Orientation orientation;

    public:

        Wall(Position pos, Orientation orient){
            position = pos;
            orientation = orient;
        }

        Position getPosition(){
            return position;
        }
        Orientation getOrientation(){
            return orientation;
        }

};