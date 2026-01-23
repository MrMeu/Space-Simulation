#include "planete.h"

void DrawCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color){
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; w++){
        for (int h = 0; h < radius * 2; h++){
            int dx = radius - w; // horizontal offset
            int dy = radius - h; // vertical offset
            if ((dx*dx + dy*dy) <= (radius * radius))
            {SDL_RenderDrawPoint(renderer, x + dx, y + dy); }
        }}}

void calc_accel (Planete astre1 , Planete astre2 , float distance , float* accel1 , float*accel2 ){
    float force ; 
    float distance_ecran = sqrt((powf((astre1.coord[0]-astre2.coord[0]),2)+(powf((astre1.coord[1]-astre2.coord[1]),2)))) ; 
    force = Const_G*((astre1.masse*astre2.masse)/(distance_ecran*1281*powf(10,3)));
    /// Calcul alpha 
    float y = abs(astre2.coord[1]-astre1.coord[1]) ; 
    float alpha = asin(y/distance_ecran) ; 
    // Calcul acceleration en fonction de x et y 
    accel1[0] = ((((force/astre1.masse)*cos(alpha))*powf(10,-3))/1281); /// Pour l'instant 1281 car on prend comme ref la distance terre lune 
    accel1[1] = ((((force/astre1.masse)*sin(alpha))*powf(10,-3))/1281);
    if (astre1.coord[0]-astre2.coord[0] > 0){
        accel1[0] = accel1[0]*-1 ; 
    }
    if (astre1.coord[1]-astre2.coord[1] > 0){
        accel1[1] = accel1[1]*-1 ; 
    }
    accel2[0] = ((((force/astre2.masse)*cos(alpha))*powf(10,-3))/1281);
    accel2[1] = ((((force/astre2.masse)*sin(alpha))*powf(10,-3))/1281);
    if (astre2.coord[0]-astre1.coord[0] > 0){
        accel2[0] = accel2[0]*-1 ; 
    }
    if (astre2.coord[1]-astre1.coord[1] > 0){
        accel2[1] = accel2[1]*-1 ; 
    } 
}

Planete apply_accel_and_vitesse(Planete astre , float *accel){
    // On stocke notre coordonées précédente dans trajectoire 
    astre.trajectoire[astre.indice_trajectoire][0] = astre.coord[0] ; 
    astre.trajectoire[astre.indice_trajectoire][1] = astre.coord[1] ;
    if (astre.indice_trajectoire +1 >=500 ){
        astre.indice_trajectoire = 0;} 
    else{astre.indice_trajectoire +=1 ;}
    // On applique l'acceleration a notre vitesse
    astre.vitesse[0] += accel[0];
    astre.vitesse[1] += accel[1];
    astre.coord[0] += round(astre.vitesse[0]);
    astre.coord[1] += round(astre.vitesse[1]);
    return astre ;
}

void update_planete (SDL_Renderer *renderer , Planete astre){
        draw_trajectory(renderer,astre);
        SDL_Color color = {astre.color[0],astre.color[1],astre.color[2],astre.color[3]} ; 
        DrawCircle(renderer,astre.coord[0],astre.coord[1],astre.radius,color);
        affiche_text(renderer,astre);
}

void draw_trajectory (SDL_Renderer *renderer ,Planete astre){
    SDL_SetRenderDrawColor(renderer,astre.color[0],astre.color[1],astre.color[2],astre.color[3]);
    for (int i =0 ; i<500 ;i++){
        //printf("%s ,%d: %d,%d\n",astre.nom,i,astre.trajectoire[i][0],astre.trajectoire[i][1]);
        if (astre.trajectoire[i][0] != 0 && astre.trajectoire[i][1] != 0){
            if (astre.trajectoire[i-1][0] != 0 && astre.trajectoire[i-1][1] != 0){
                if (i != 0 && i != astre.indice_trajectoire){
                    SDL_RenderDrawLine(renderer,astre.trajectoire[i][0],astre.trajectoire[i][1],astre.trajectoire[i-1][0],astre.trajectoire[i-1][1]);
                }
                }
            }
        }
    }

void affiche_text(SDL_Renderer *renderer , Planete astre){
    char txt_buffer1[100] ; 
    char txt_buffer2[100] ;
    int a = round(sqrt((astre.radius*astre.radius)/2));
    sprintf(txt_buffer1,"Coordonnees :(%d;%d)",astre.coord[0],astre.coord[1]) ; 
    sprintf(txt_buffer2,"Vitesse :(%0.1f;%0.1f)",astre.vitesse[0],astre.vitesse[1]) ; 
    TTF_Font *Bold = TTF_OpenFont("DejaVuSans-Bold.ttf" , 10) ;
    SDL_Color color = {astre.color[0],astre.color[1],astre.color[2]}; 
    SDL_Surface *txt_texte1 = TTF_RenderText_Solid(Bold,txt_buffer1,color); 
    SDL_Surface *txt_texte2 = TTF_RenderText_Solid(Bold,txt_buffer2,color);
    SDL_Texture* txt_texture1 = SDL_CreateTextureFromSurface(renderer, txt_texte1);
    SDL_Texture* txt_texture2 = SDL_CreateTextureFromSurface(renderer, txt_texte2);
    SDL_Rect txt_coord_rect1  = {astre.coord[0]+a,astre.coord[1]+a,150,20}; 
    SDL_Rect txt_coord_rect2  = {astre.coord[0]+a,astre.coord[1]+20+a,150,20}; 
    SDL_RenderCopy(renderer, txt_texture1, NULL, &txt_coord_rect1);
    SDL_RenderCopy(renderer, txt_texture2, NULL, &txt_coord_rect2);
    SDL_FreeSurface(txt_texte1);
    SDL_FreeSurface(txt_texte2);
    SDL_DestroyTexture(txt_texture1);
    SDL_DestroyTexture(txt_texture2);


}

