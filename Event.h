#ifndef EVENT_H
#define EVENT_H

#include "Position.h"
#include "Wall.h"
#include <vector>
#include <functional>
#include <type_traits>

class Event{
    public:
        virtual ~Event() = default;
};

class WallEvent : public Event{
public:
    Position pos;
    Orientation orient;

    WallEvent(Position p, Orientation o) : pos(p), orient(o) {}
};

class StepEvent : public Event{
public:
    int direction;   //0 -вверх, 1-вниз, 2-влево, 3-вправо
    StepEvent(int dir) : direction(dir) {}
};

class KeyboardEvent : public Event {
public:
    int key;
    KeyboardEvent(int k) : key(k) {}
};

class CloseEvent : public Event {
public:
    CloseEvent() {}
};

template <typename T>
class EventDispatcher{
    static_assert(std::is_base_of<Event, T>::value, "T must inherit from Event");

    std::vector<std::function<void(const T&)>> listeners;

    public:
        void subscribe(std::function<void(const T&)> callback){
            listeners.push_back(callback);
        }

        void dispatch(const T& event) {
            for (auto& listener : listeners) {
                listener(event);
            }
        }
};

#endif