#ifndef EXCEPTION_H
#define EXCEPTION_H

class Exception{
public:
    virtual ~Exception();
    virtual const char * error()const;
};
class ExceptionOutOfRange: public Exception {
public:
    virtual const char* error() const override;
};
class ExceptionNotNeighbor: public Exception {
public:
    virtual const char* error() const override;
};
class ExceptionNoPath: public Exception{
public:
    virtual const char * error()const;
};

class ExceptionInvalidWall: public Exception{
public:
    virtual const char * error()const;
};

class ExceptionWallCollision: public Exception{
public:
    virtual const char * error()const;
};
class ExceptionIncorrectId: public Exception{
public:
    const char* error() const override;
};
class ExceptionWrongKey: public Exception{
public:
    const char* error() const override;
};
#endif