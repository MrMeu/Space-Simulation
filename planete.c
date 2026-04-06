#include "planete.h"

int scale = 1281 ; // Echelle au depart du programme , correspond a la distance terre lune sur 1000px (je crois)
int screen_scale = 100 ;
int offset_x = 0 ;
int offset_y = 0 ;


void DrawCircle(SDL_Renderer *renderer, int x, int y, int radius, SDL_Color color){
    int dx ; 
    int dy ; 
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
    for (int w = 0; w < radius * 2; w++){
        for (int h = 0; h < radius * 2; h++){
            dx = radius - w; // horizontal offset
            dy = radius - h; // vertical offset
            if ((dx*dx + dy*dy) <= (radius * radius))
            {SDL_RenderDrawPoint(renderer, x + dx, y + dy); }
        }}}

Planete calc_accel (Planete astre , Planete *tab_planete , int * pt_nb_planete ){
    double force ;
    float distance_ecran ; 
    float y; 
    float alpha ;
    float ajout_accel[2] ;
    for (int i = 0 ; i<*pt_nb_planete ; i++ ) {
        ajout_accel[0] = 0 ;
        ajout_accel[1] = 0 ;
        Planete astreI = tab_planete[i] ; 
        if (strcmp(astre.nom,astreI.nom) != 0 && astreI.is_destroyed == SDL_FALSE && astre.is_destroyed == SDL_FALSE){ 
            distance_ecran = sqrt((powf((astreI.coord[0]-astre.coord[0]),2)+(powf((astreI.coord[1]-astre.coord[1]),2)))); 
            force = Const_G*((astre.masse*astreI.masse)/(distance_ecran*scale*powf(10,3)));
            /// Calcul alpha 
            y = abs(astreI.coord[1]-astre.coord[1]) ; 
            if (distance_ecran != 0){
            alpha =  asin(y/distance_ecran) ;} 
            
            // Calcul acceleration en fonction de x et y 
            ajout_accel[0] = ((((force/astre.masse)*cos(alpha))*powf(10,-3))/scale);  
            ajout_accel[1] = ((((force/astre.masse)*sin(alpha))*powf(10,-3))/scale);
            if (astre.coord[0]-astreI.coord[0] > 0){
                ajout_accel[0] = ajout_accel[0]*-1 ; 
            }
            if (astre.coord[1]-astreI.coord[1] > 0){
                ajout_accel[1] = ajout_accel[1]*-1 ; 
            }
            astre.accel[0] += ajout_accel[0] ; 
            astre.accel[1] += ajout_accel[1] ; 
        }
    }
    // On stocke notre coordonées précédente dans trajectoire 
    astre.trajectoire[astre.indice_trajectoire][0] = astre.coord[0] ; 
    astre.trajectoire[astre.indice_trajectoire][1] = astre.coord[1] ;
    if (astre.indice_trajectoire +1 >=500 ){
        astre.indice_trajectoire = 0;} 
    else{astre.indice_trajectoire +=1 ;}
    // On applique l'acceleration a notre vitesse
    astre.vitesse[0] += astre.accel[0];
    astre.vitesse[1] += astre.accel[1];
    astre.accel[0] = 0 ;
    astre.accel[1] = 0 ;
    astre.coord[0] += round(astre.vitesse[0]);
    astre.coord[1] += round(astre.vitesse[1]);
    astre.HitBox.x = (astre.coord[0]-astre.radius/2)*screen_scale/100 + offset_x ;
    astre.HitBox.y = (astre.coord[1]-astre.radius/2)*screen_scale/100 + offset_y ;
    return astre ;
}


void update_planete (SDL_Renderer *renderer , Planete astre){
        draw_trajectory(renderer,astre);
        SDL_Color color = {astre.color[0],astre.color[1],astre.color[2],astre.color[3]} ; 
        if (astre.coord[0]*screen_scale/100+offset_x <= 1000 && astre.coord[1]*screen_scale/100+offset_y <= 1000 && astre.is_destroyed == SDL_FALSE){
            DrawCircle(renderer,astre.coord[0]*screen_scale/100 + offset_x,astre.coord[1]*screen_scale/100 + offset_y,astre.radius*screen_scale/100,color);
            affiche_text(renderer,astre);
        }
    }

void draw_trajectory (SDL_Renderer *renderer ,Planete astre){
    SDL_SetRenderDrawColor(renderer,astre.color[0],astre.color[1],astre.color[2],astre.color[3]);
    for (int i =1 ; i<500 ;i++){
            if (astre.trajectoire[i-1][0] != 0 && astre.trajectoire[i-1][1] != 0 && astre.is_destroyed == SDL_FALSE){
                if (i != 0 && i != astre.indice_trajectoire){
                    SDL_RenderDrawLine(renderer,astre.trajectoire[i][0]*screen_scale/100 + offset_x,astre.trajectoire[i][1]*screen_scale/100 + offset_y,astre.trajectoire[i-1][0]*screen_scale/100 + offset_x,astre.trajectoire[i-1][1]*screen_scale/100 + offset_y);
                }
                
            }
        }
    }

void affiche_text(SDL_Renderer *renderer , Planete astre){
    astre.a = round(sqrt((astre.radius*astre.radius)/2));
    sprintf(astre.txt_buffer1,"Coordonnees :(%d;%d)",astre.coord[0],astre.coord[1]) ; 
    sprintf(astre.txt_buffer2,"Vitesse :(%0.1f;%0.1f)",astre.vitesse[0],astre.vitesse[1]) ; 
    TTF_Font *Bold = TTF_OpenFont("DejaVuSans-Bold.ttf" , 10) ;
    SDL_Color color = {astre.color[0],astre.color[1],astre.color[2]}; 
    SDL_Surface *txt_texte1 = TTF_RenderText_Solid(Bold,astre.txt_buffer1,color); 
    SDL_Surface *txt_texte2 = TTF_RenderText_Solid(Bold,astre.txt_buffer2,color);
    SDL_Texture* txt_texture1 = SDL_CreateTextureFromSurface(renderer, txt_texte1);
    SDL_Texture* txt_texture2 = SDL_CreateTextureFromSurface(renderer, txt_texte2);
    SDL_Rect txt_coord_rect1  = {astre.coord[0]*screen_scale/100+astre.a + offset_x,astre.coord[1]*screen_scale/100+astre.a + offset_y,150,20}; 
    SDL_Rect txt_coord_rect2  = {astre.coord[0]*screen_scale/100+astre.a + offset_x,astre.coord[1]*screen_scale/100+20+astre.a + offset_y,150,20}; 
    SDL_RenderCopy(renderer, txt_texture1, NULL, &txt_coord_rect1);
    SDL_RenderCopy(renderer, txt_texture2, NULL, &txt_coord_rect2);
    SDL_FreeSurface(txt_texte1);
    SDL_FreeSurface(txt_texte2);
    SDL_DestroyTexture(txt_texture1);
    SDL_DestroyTexture(txt_texture2);
    TTF_CloseFont(Bold);
}

Planete init_planete(char nom[20],int coord0,int coord1 , float vitesse0,float vitesse1 , float masse ,int color0,int color1 , int color2 ,int radius ,int *pt_nb_planete , Planete *tab_planete){
    Planete astre;
    strcpy(astre.nom, nom) ; 
    astre.coord[0] = coord0 ;
    astre.coord[1] = coord1 ;
    astre.vitesse[0] = vitesse0 ; 
    astre.vitesse[1] = vitesse1 ; 
    astre.accel[0]= 0 ; 
    astre.accel[1] = 0 ;
    astre.masse = masse ; 
    astre.radius = radius ; 
    astre.color[0] = color0 ;
    astre.color[1] =  color1; 
    astre.color [2 ]= color2 ;
    astre.color[3] =  100 ; 
    astre.indice_trajectoire = 0 ;
    astre.HitBox.h  = radius*screen_scale/100 ; 
    astre.HitBox.w = radius*screen_scale/100 ;
    astre.HitBox.x = (coord0 - radius/2)*screen_scale/100 + offset_x ;
    astre.HitBox.y = (coord1 - radius/2)*screen_scale/100 + offset_y ;
    astre.is_destroyed = SDL_FALSE ;
    for (int i = 0 ; i<500 ; i++){
        astre.trajectoire[i][0] = 0 ;
        astre.trajectoire[i][1] = 0 ;
    }
    tab_planete[*pt_nb_planete] = astre ; 
    *pt_nb_planete +=1 ; 
    return astre ;
}

void affiche_caracteristique_planete (Planete  astre) {
    printf("Nom : %s\n",astre.nom) ;
    printf("Coordonnees : (%d,%d)\n Vitesse : (%f,%f)\n Acceleration :(%f,%f)\n", astre.coord[0],astre.coord[1],astre.vitesse[0],astre.vitesse[1],astre.accel[0],astre.accel[1]);
    printf("Masse :%f\n",astre.masse) ; 
    printf("Radius :%f\n",astre.radius) ; 
}

void calculating_scale(int modifier) {
    if (screen_scale + (modifier*10) > 0 && screen_scale + (modifier*10 <100)){
        screen_scale = screen_scale + (modifier*10) ; 
        printf("The screen_scale is now :%d\n",screen_scale); 
    } 
}

void calculation_offset(int pos_x , int pos_y){
    offset_x = pos_x/2 ; 
    offset_y = pos_y/2 ; 
}

void camera_focus_calculation(Planete astre ){
    if (astre.is_destroyed == SDL_FALSE){
    offset_x = 500-(astre.coord[0])*screen_scale/100 ; 
    offset_y = 500-(astre.coord[1])*screen_scale/100 ;}
    //printf("offset x : %d , offset y : %d", offset_x , offset_y);
    
}

Planete mouse_click_on_planete (int mouse_pos_x , int mouse_pos_y , Planete astre ){
    //printf("astre.nom : %s , astre.HitBox.x : %d ,mouse_pos_x : %d , astre.hitbox.y : %d ,mouse_pos_y : %d \n ",astre.nom , astre.HitBox.x,mouse_pos_x,astre.HitBox.y,mouse_pos_y);
    if (mouse_pos_x > astre.HitBox.x && mouse_pos_x < astre.HitBox.x+astre.radius){
        if (mouse_pos_y > astre.HitBox.y && mouse_pos_y < astre.HitBox.y+astre.radius){

            astre.camera_focus = SDL_TRUE ;
            printf("focus sur : %s\n",astre.nom);
            return astre ;
        }
    }    
    astre.camera_focus = SDL_FALSE ; 
    return astre ; 
}
        

Planete check_collisions( Planete astreA , Planete astreB){
    if (SDL_HasIntersection(&astreA.HitBox,&astreB.HitBox) == SDL_TRUE ){
        printf("collision between : %s , %s\n",astreA.nom,astreB.nom);
        if (astreA.masse >= astreB.masse){  
            astreA.vitesse[0] = astreA.vitesse[0] + astreB.vitesse[0]*astreB.masse/astreA.masse ;
            astreA.vitesse[1] = astreA.vitesse[1] + astreB.vitesse[1]*astreB.masse/astreA.masse ;
            astreA.masse += astreB.masse ;
            astreA.radius += astreB.radius*astreB.masse/astreA.masse ; 
            
        }
        else {
            astreA.is_destroyed = SDL_TRUE ; 
        }
    }
    return astreA ; 
    
}
    
