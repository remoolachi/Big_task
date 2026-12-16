#ifndef EXCEPTION_H
#define EXCEPTION_H

class Exception{
public:
    virtual ~Exception() {}
    virtual const char * error()const{
        return "Error404";
    }
};
class ExceptionOutOfRange: public Exception {
public:
    virtual const char* error() const override {
        return "Position out of range";
    }
};
class ExceptionNotNeighbor: public Exception {
public:
    virtual const char* error() const override {
        return "Cells are not neighbors";
    }
};
class ExceptionNoPath: public Exception{
public:
    virtual const char * error()const{
        return "No path between cells (wall blocks)";
    }
};

class ExceptionInvalidWall: public Exception{
public:
    virtual const char * error()const{
        return "Invalid wall position or orientation";
    }
};

class ExceptionWallCollision: public Exception{
public:
    virtual const char * error()const{
        return "Wall collides with another wall or border";
    }
};
class ExceptionIncorrectId: public Exception{
public:
    const char* error() const override {
        return "Incorrect player id";
    }
};
class ExceptionWrongKey: public Exception{
public:
    const char* error() const override {
        return "Wrong key";
    }
};
#endif