#include "Exception.h"

Exception::~Exception() {}
const char * Exception::error()const{
    return "Error404";
}

const char* ExceptionOutOfRange::error() const{
    return "Position out of range";
}

const char* ExceptionNotNeighbor::error() const {
    return "Cells are not neighbors";
}

const char * ExceptionNoPath::error()const{
    return "No path between cells";
}

const char * ExceptionInvalidWall::error()const{
    return "Invalid wall position or orientation";
}

const char * ExceptionWallCollision::error()const{
    return "Wall collides with another wall or border";
}

const char* ExceptionIncorrectId::error() const{
    return "Incorrect player id";
}

const char* ExceptionWrongKey::error() const{
    return "Wrong key";
}
