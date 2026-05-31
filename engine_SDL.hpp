#include"inc/SDL.h" 
#include<stdio.h> 
#include<iostream>  
#include"inc/SDL.h"  
#include<vector> 


using  namespace  std;

namespace  SDL  
{
       SDL_Rect  window_rect =  {SDL_WINDOWPOS_CENTERED , SDL_WINDOWPOS_CENTERED,300,500};
       SDL_Color clr_window  =  {255,255,255,255};
       SDL_Window  *fenetre =  NULL;  
       SDL_Renderer  *rendu =  NULL;  
       SDL_Event   evt_listener;

       SDL_Rect   plateform_rect  =   {0, window_rect.h * (3/4),67,15};    
       SDL_Rect   player_rect  =  {(window_rect.w / 2) - (30/2) ,(window_rect.h/ 2) - (30/2) ,30,30};      
       SDL_Color  plateform_color  =  {12,12,45,255}; 
       SDL_Color  player_color  =  {123,0,0,123};
       std::vector<SDL_Rect>array_plateform;      
       int  delayRun  =  25;  
       int  middleScreen =   window_rect.h /  2;
       int  ecartMaxY  =  60;  
       int  ecartMinY  =  5;
       int ecartMaxBorder   =  plateform_rect.x  - 25  -  plateform_rect.w;
       int  ecartMinBorder  =  5;   
       float  vy =  0;  
       float  vsaut =  -7.6;  
       float  gravity =  0.9; 
       bool  isRunning =  true;  
       bool  isplateformFall =  false;   
       bool  isJumpingPlayer =  false;




       void   DestroyAllResssourceWindow()  
       {  
          SDL_DestroyRenderer(rendu);
          SDL_DestroyWindow(fenetre);  
       }
       
};