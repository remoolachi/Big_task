#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "Event.h"

class Keyboard{
public:
    Keyboard(EventDispatcher<KeyboardEvent>& kd, EventDispatcher<CloseEvent>& cd);

    void Dispatch();
private:
    EventDispatcher<KeyboardEvent>& keyboardDisatcher;
    EventDispatcher<CloseEvent>& closeDisatcher;
};
#endif