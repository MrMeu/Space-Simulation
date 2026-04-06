#ifndef PLANETE_H
#define PLANETE_H
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#include <string.h>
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
    double accel[2] ; 
    SDL_Rect HitBox ; 
    SDL_bool camera_focus ; 
    SDL_bool is_destroyed ; 
    char txt_buffer1[1000] ; 
    char txt_buffer2[100] ; 
    int a ; 
}; 

typedef struct planete Planete ; 

void DrawCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color);
//Planete apply_accel_and_vitesse(Planete astre , float *accel);
void update_planete (SDL_Renderer *renderer , Planete astre);
//void calc_accel (Planete astre1 , Planete astre2 , float distance , float* accel1 , float*accel2 );
Planete calc_accel (Planete astre , Planete *tab_planete , int * pt_nb_planete );
void draw_trajectory (SDL_Renderer *renderer ,Planete astre);
void affiche_text(SDL_Renderer *renderer , Planete astre);
Planete init_planete(char nom[20],int coord0,int coord1 , float vitesse0,float vitesse1 , float masse ,int color0,int color1 , int color2 ,int radius ,int *nb_planete , Planete *tab_planete);
void affiche_caracteristique_planete (Planete  astre) ; 
void calculating_scale(int modifier);
void calculation_offset(int pos_x,int pos_y);
Planete mouse_click_on_planete (int mouse_pos_x , int mouse_pos_y , Planete astre);
void camera_focus_calculation(Planete astre );
Planete check_collisions( Planete astreA , Planete astreB) ; 

#endif