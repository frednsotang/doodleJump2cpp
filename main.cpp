#include<stdio.h> 
#include<iostream>  
#include"inc/SDL.h" 
#include "./engine_SDL.hpp"  
#include<algorithm> 
#include<stdbool.h> 
#include<time.h>


#undef  main

using  namespace  std; 
using  namespace  SDL; 
int main(int argv   ,  char ** args)  
{  
      
        srand((unsigned)time(NULL)); 

      if(SDL_Init(SDL_INIT_VIDEO)   <  0)  
      {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur  %s",SDL_GetError()); 
      }else   std::cout<<  "wouah  l'initialisation  il a fonctionne "<<std::endl;  

      if(SDL_CreateWindowAndRenderer(SDL::window_rect.w , SDL::window_rect.h ,0,&SDL::fenetre,&SDL::rendu)  <  0)  
      {
           SDL_LogError(SDL_LOG_CATEGORY_APPLICATION , "erreur  %s",SDL_GetError());    
      }else  std::cout<<  " wouah  Ma petite  fenetre  s'affiche bien  j 'ai bien  ca"<<std::endl;  
       

       SDL_SetWindowTitle(SDL::fenetre ,  "doodle  demo"); 
        
       for(size_t   i  =  1;  i  <=  20; i+=1) 
       {
          SDL::plateform_rect.y  +=   rand()  % (SDL::ecartMaxY  -  SDL::ecartMinY)   +  plateform_rect.h;
           SDL::plateform_rect.x  =  rand()  %  (SDL::window_rect.w  -  SDL::ecartMinBorder + 20); 
          SDL::array_plateform.push_back(SDL::plateform_rect);
       }
       
       //std::cout<<SDL::array_plateform.size() <<std::endl;   
         SDL::player_rect.x =  SDL::array_plateform[5].x  +  ((SDL::array_plateform[5].w  /  2)  -(SDL::player_rect.w / 2));   

       //   set  vy =  vsaut 

       SDL::vy =  vsaut;

       SDL::player_rect.y  =  SDL::array_plateform[5].y  -  SDL::player_rect.h; 
         
      do  
      {     
          
         //  Handle  input  

         SDL_PollEvent(&SDL::evt_listener);  
         if(evt_listener.type ==  SDL_QUIT)    SDL::isRunning =  false;  
         
         else if(SDL::evt_listener.type ==  SDL_KEYDOWN)  
         {
                  switch(SDL::evt_listener.key.keysym.sym)  
                  {
                      case  SDLK_LEFT  :   SDL::player_rect.x -= 2 * 5;  break;  
                      case  SDLK_RIGHT :    SDL::player_rect.x += 2* 5;   break;
                      case  SDLK_p    :    SDL::isJumpingPlayer =  true;  break;
                   }
         }

         //   update  
         
         
         if(SDL::isJumpingPlayer)  
         {
             SDL::player_rect.y += SDL::vy;  
             SDL::vy+=SDL::gravity;
       }   
     
      //collision  detected  

       for(auto   &p   : SDL::array_plateform) 
       {
               if(SDL_HasIntersection(&SDL::player_rect , &p))  
               {
                    SDL::player_rect.y =  p.y  -  SDL::player_rect.h;
                    SDL::vy =  vsaut;
               }

                if(SDL::player_rect.y  +  SDL::player_rect.h  <=   SDL::window_rect.h  /  2) 
                    {
                             SDL::isplateformFall  =  true;
                    }  

                    if(SDL::isplateformFall) 
                    {
                          p.y+=1; 
                          if(p.y  +  p.h  >=   SDL::window_rect.h) 
                              {
                                p.y =  0  +  p.h +  40;  
                                p.x = rand() %  (SDL::ecartMaxBorder  -  SDL::ecartMinBorder);
                              }
                          SDL::isplateformFall =  false;
                    } 
       }   


         



         //  clear  render window 

         SDL_SetRenderDrawColor(SDL::rendu  , SDL::clr_window.r  ,  SDL::clr_window.g ,  SDL::clr_window.b ,  SDL::clr_window.a);  
         SDL_RenderClear(SDL::rendu);     
          
          //  draw plateform   

           for(auto  &plateform    :  array_plateform )  
           {
                  SDL_SetRenderDrawColor(SDL::rendu ,  SDL::plateform_color.r  ,  SDL::plateform_color.g  ,  SDL::plateform_color.b ,  SDL::plateform_color.a);   
                  SDL_RenderFillRect(SDL::rendu,&plateform);   
           }   

           //  draw   player   

           SDL_SetRenderDrawColor(SDL::rendu , SDL::player_color.r  , SDL::player_color.g ,  SDL::player_color.b ,  SDL::player_color.a);   
           SDL_RenderFillRect(SDL::rendu,&SDL::player_rect);

         //   refresh  window  render  

         SDL_RenderPresent(SDL::rendu); 
         SDL_Delay(SDL::delayRun);

      }while(SDL::isRunning  !=  false);  

      SDL::DestroyAllResssourceWindow();
    

      SDL_Quit();
      return  1;
}