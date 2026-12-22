#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "Event.h"
#include "Position.h"
#include "Direction.h"
#include "Render.h"
#include "Wall.h"
class Keyboard{
public:
    //Keyboard(EventDispatcher<WallEvent>& wd, EventDispatcher<StepEvent>& sd) : wallDispatcher(wd), stepDispatcher(sd) {}
    Keyboard(EventDispatcher<KeyboardEvent>& kd, EventDispatcher<CloseEvent>& cd) : keyboardDisatcher(kd), closeDisatcher(cd) {}

    void Dispatch(){
        SDL_Event event;
        int flag = 1;
        while (SDL_PollEvent(&event) && flag){
            if (event.type == SDL_QUIT){
                closeDisatcher.dispatch(CloseEvent());
                flag = 0;
            }
            if (event.type == SDL_KEYDOWN){
                switch (event.key.keysym.sym){
                    case SDLK_ESCAPE:
                        closeDisatcher.dispatch(CloseEvent());
                        flag = 0;
                    default:
                        keyboardDisatcher.dispatch(KeyboardEvent(event.key.keysym.sym));
                }
            }
        }
    }
private:

    EventDispatcher<KeyboardEvent>& keyboardDisatcher;
    EventDispatcher<CloseEvent>& closeDisatcher;
};
#endif