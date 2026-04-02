#include "event.h"

int HandleMouseWheel (SDL_MouseWheelEvent event){
    
    printf("La souris a scrolle de : %d\n",event.y) ; 
    return event.y ; 
        }
    
mouse_pos HandleMouseClick(){
    mouse_pos res ; 
    SDL_GetMouseState(&res.x,&res.y) ; 
    printf("La souris est a la position : %d,%d\n",res.x,res.y) ;
    return res ; 
 }        
        
    


