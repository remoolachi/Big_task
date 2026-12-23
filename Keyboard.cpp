#include "Keyboard.h"
#include "Render.h"

Keyboard::Keyboard(EventDispatcher<KeyboardEvent>& kd, EventDispatcher<CloseEvent>& cd) : keyboardDisatcher(kd), closeDisatcher(cd) {}

void Keyboard::Dispatch(){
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

