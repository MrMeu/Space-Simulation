#ifndef PLANETE_H
#define PLANETE_H
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#define Const_G 6.67*powf(10.0,-11.0)

struct planete {
    char nom[20] ; 
    int coord[2]; 
    int trajectoire[500][2] ; 
    float vitesse[2] ; 
    float masse ;
    int color[4] ; 
    int radius ; 
    int indice_trajectoire ;
}; 

typedef struct planete Planete ; 

void DrawCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color);
Planete apply_accel_and_vitesse(Planete astre , float *accel);
void update_planete (SDL_Renderer *renderer , Planete astre);
void calc_accel (Planete astre1 , Planete astre2 , float distance , float* accel1 , float*accel2 );
void draw_trajectory (SDL_Renderer *renderer ,Planete astre);
void affiche_text(SDL_Renderer *renderer , Planete astre);
#endif