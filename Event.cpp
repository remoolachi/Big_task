
#include "Event.h"

WallEvent::WallEvent(Position p, Orientation o) : pos(p), orient(o) {}

StepEvent::StepEvent(int dir) : direction(dir) {}

KeyboardEvent::KeyboardEvent(int k) : key(k) {}

CloseEvent::CloseEvent() {}

