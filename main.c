#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "planete.h"
#include "event.h"

int main(int argc, char *argv[]){
    if(SDL_Init(SDL_INIT_VIDEO) < 0)  // initialisation de la SDL
    {
       printf("Erreur d'initialisation de la SDL : %s", SDL_GetError());
       SDL_Quit();
       return 1;} // Si notre initialisation ne fonctionne pas on quite SDL 
    if(TTF_Init()==-1) {
	    printf("TTF_Init: %s\n", TTF_GetError());
	    SDL_Quit();
	    return 1;}
        
    /// Creation de la fenêtre nommée win    
    SDL_Window *win = SDL_CreateWindow("SPACE",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1000,1000,SDL_WINDOW_SHOWN);
    /// Creation du renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    /// Creation d'une police d'ecriture 
    TTF_Font* font = TTF_OpenFont("DejaVuSans-Bold.ttf",12);
    SDL_Color color = {255,255,255,100};
    int fin = 0;
    /// Definition memoire planetes 
    int nombre_planete = 0 ;  
    int * pt_nb_planete = &nombre_planete ; 
    Planete *tab_planete = malloc(10*sizeof(Planete)) ; 
    Planete lune = init_planete("Lune",200,500,05,15.83,6.64*powf(10,22),255,255,255,10,pt_nb_planete, tab_planete);
    Planete terre = init_planete("Terre",500,500,0,0,6.64*powf(10,24),0,0,255,20 ,pt_nb_planete, tab_planete);
    Planete objetx = init_planete("x",800,500,5,2,6.64*powf(10,22),255,0,0,10 ,pt_nb_planete, tab_planete) ;
    Planete objety = init_planete("y",400,700,4,-10,6.64*powf(10,22),255,255,0,10 ,pt_nb_planete, tab_planete) ;
    Planete objetr = init_planete("r",100,100,-4,4,6.64*powf(10,23),155,255,123,10 ,pt_nb_planete, tab_planete) ;
    Planete objett = init_planete("t",900,700,-40,-10,6.64*powf(10,21),255,123,123,10 ,pt_nb_planete, tab_planete) ;
    SDL_Event evt ; 
    int mousewheel = 0;
    mouse_pos Mouse_Pos ; 
    //SDL_WaitEvent(&evt) ;
    while(fin != 1 ){
        
        //printf("%d,%d,",Mouse_Pos.x,Mouse_Pos.y);
        while (SDL_PollEvent(&evt)){
            switch(evt.type){
            case SDL_MOUSEWHEEL : 
                mousewheel  = HandleMouseWheel (evt);
                calculating_scale(mousewheel) ; 
                break ; 

            case SDL_MOUSEBUTTONDOWN : 
                if (evt.button.button == SDL_BUTTON_LEFT ) {
                    Mouse_Pos =  HandleMouseClick() ; 
                    for (int i =0 ; i<nombre_planete ; i++){
                        tab_planete[i] = mouse_click_on_planete(Mouse_Pos.x,Mouse_Pos.y,tab_planete[i]);
                        }
                        break ; 
                    }
                    //calculation_offset(Mouse_Pos.x,Mouse_Pos.y) ; 

            case SDL_QUIT : 
                SDL_Quit() ; 
                exit(EXIT_SUCCESS);
                break ; 
            default : 
                break ; 
            }
        } 
        for (int i =0 ; i<nombre_planete ; i++){
            //affiche_caracteristique_planete(tab_planete[0]);
            tab_planete[i] = calc_accel(tab_planete[i],tab_planete,pt_nb_planete);
            if (tab_planete[i].camera_focus == SDL_TRUE){
                            camera_focus_calculation(tab_planete[i]) ; 
            }
            update_planete(renderer,tab_planete[i]);
        }
        SDL_RenderPresent(renderer);
        //printf("Erreur : %s\n", SDL_GetError());
        SDL_SetRenderDrawColor(renderer,0,0,0,100);
        SDL_RenderClear(renderer);
        //SDL_Delay(1000);
    }

}