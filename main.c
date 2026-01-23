#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "planete.h"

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
    Planete lune = {"Lune",{200,500},{0,0},{0,10},7.35*powf(10,22),{255,255,255,100},10,0};
    Planete terre = {"Terre",{500,500},{0,0},{0,0},5.972*powf(10,24),{0,0,255,100},20,0};
    Planete objetx = {"x",{800,500},{0,0},{0,5},6.64*powf(10,22),{255,0,0,100},10,0} ;
    ///Definition acceleration planete
    float accelT_L[2] = {0.0,0.0}; 
    float accelL_T[2] = {0.0,0.0};
    float accelX_L[2] = {0.0,0.0}; 
    float accelX_T[2] = {0.0,0.0};
    float accelL_X[2] = {0.0,0.0}; 
    float accelT_X[2] = {0.0,0.0};
    float *pt_accelT_L = accelT_L ; 
    float *pt_accelL_T = accelL_T ; 
    float *pt_accelX_L = accelX_L ; 
    float *pt_accelX_T = accelX_T ; 
    float *pt_accelL_X= accelL_X ; 
    float *pt_accelT_X = accelT_X ; 

    while(fin != 1 ){
        calc_accel(terre,lune,384400.0*powf(10,3),pt_accelT_L,pt_accelL_T);
        calc_accel(terre,objetx,384400.0*powf(10,3),pt_accelT_X,pt_accelX_T);
        calc_accel(lune,objetx,384400.0*powf(10,3),pt_accelL_X,pt_accelX_L);
        lune = apply_accel_and_vitesse(lune,pt_accelL_T);
        lune = apply_accel_and_vitesse(lune,pt_accelL_X);
        terre = apply_accel_and_vitesse(terre,pt_accelT_L);
        terre = apply_accel_and_vitesse(terre,pt_accelT_X);
        objetx = apply_accel_and_vitesse(objetx,pt_accelX_L);
        objetx = apply_accel_and_vitesse(objetx,pt_accelX_T);
        SDL_SetRenderDrawColor(renderer,0,0,0,100);
        SDL_RenderClear(renderer);
        update_planete(renderer,lune) ; 
        update_planete(renderer,terre);
        update_planete(renderer,objetx);
        SDL_RenderPresent(renderer);
        //SDL_Delay(10);
    
    }

}