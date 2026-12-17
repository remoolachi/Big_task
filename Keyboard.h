#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "Event.h"
#include "Exception.h"
#include "Direction.h"
#include <iostream>
#include "Render.h"
class Keyboard{
    public:
        Keyboard(EventDispatcher<WallEvent>& wd, EventDispatcher<StepEvent>& sd) : wallDispatcher(wd), stepDispatcher(sd) {}

        void Dispatch(){
        SDL_Event event;
        if (!SDL_PollEvent(&event)) return;   // нет событий — выходим

        if (event.type == SDL_KEYDOWN){
            switch (event.key.keysym.sym){
                case SDLK_w: 
                    stepDispatcher.dispatch(StepEvent(UP));
                    break;
                case SDLK_s:
                    stepDispatcher.dispatch(StepEvent(DOWN));
                    break;
                case SDLK_a:
                    stepDispatcher.dispatch(StepEvent(LEFT));
                    break;
                case SDLK_d:
                    stepDispatcher.dispatch(StepEvent(RIGHT));
                    break;
            }
        } else if (event.type == SDL_QUIT) {
            shouldClose = true;
        }
    }

    bool ShouldClose() const {
        return shouldClose;
    }
    private:
        EventDispatcher<WallEvent>& wallDispatcher;
        EventDispatcher<StepEvent>& stepDispatcher;

        bool shouldClose = false;

        void handleWall(){
            int cursorX = 4;
            int cursorY = 4;
            Orientation orient = Orientation::Horizontal;
            bool cont = true; //флаг продолжения работы цикла (выбора расположения и вида стенки)
            std::cout<< "WASD — двигать, H/V — ориентация, E — поставить, Q — отмена";
            while (cont){
                //за что отвечат клавиши (это по идее надо вывести на экран для игрока)
                char key;
                std::cin >> key;

                if (key == 'w' && cursorY > 0){ //вперёд
                    cursorY--;
                }
                else if (key == 's' && cursorY < 7){ //назад
                    cursorY++;
                }
                else if (key == 'a' && cursorX > 0){ //влево
                    cursorX--;
                }
                else if (key == 'd' && cursorX < 7){ //вправо
                    cursorX++;
                }
                else if (key == 'h'){ //горизонтальная
                    orient = Orientation::Horizontal;
                }
                else if (key == 'v'){
                    orient = Orientation::Vertical; //вертикальная
                }
                else if (key == 'e'){ //подтвердить
                    wallDispatcher.dispatch(WallEvent(Position(cursorX, cursorY), orient));
                    cont = false;
                }
                else if (key == 'q'){ //отмена
                    cont = false;
                }
                else{ //ну и это на всякий
                    throw ExceptionWrongKey();
                }
            }
        }

        void handleStep(){
            char dir;
            std::cout << "WASD — направление хода";
            std::cin >> dir;

            int d = -1;
            if (dir == 'w'){
                d = UP;
            }
            else if (dir == 's'){
                d = DOWN;
            }
            else if (dir == 'a'){
                d = LEFT;
            }
            else if (dir == 'd'){
                d = RIGHT;
            }

            else{
                throw ExceptionWrongKey();
            }

            stepDispatcher.dispatch(StepEvent(d));
        }
};
#endif