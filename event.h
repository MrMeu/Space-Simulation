#ifndef EVENT_H
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
struct Mouse_Pos {

    int x ; 
    int y ;
};
typedef struct Mouse_Pos mouse_pos ; 
int HandleMouseWheel ();
mouse_pos HandleMouseClick() ; 
#endif