#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <signal.h>
#include <stdbool.h>

static bool sigC = true;

void handle_sigint(int sig){ (void)sig; sigC = false; }

int main(int ac, char **av)
{
    if (ac != 2)
    {
        printf("Usage: ./BMPImageLoader <img/'image name'>\n");
        return(0);
    }
    //
    SDL_Window *pWin = NULL;
    SDL_Renderer *pRender = NULL;
    SDL_Surface *pTempSurface = NULL; 
    SDL_Texture *pTexture = NULL;
    bool loop = true;
    //
    signal(SIGINT, handle_sigint);
    //
    if (!SDL_Init(SDL_INIT_VIDEO))                                                                      // sdl init
    {
        printf("SDL Init Error: %s\n", SDL_GetError());                                                 // sdl get error
        return (1);
    }
    //
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());                   // sdl get current display mode
    if (!mode) 
    {
        printf("Erreur display mode: %s\n", SDL_GetError());                                            // sdl get error
        SDL_Quit();                                                                                     // sdl quit
        return (1);
    }
    //
    const float wMax = mode->w * 0.9f; 
    const float hMax = mode->h * 0.9f;
    //
    pTempSurface = SDL_LoadBMP(av[1]);                                                                  // sdl load BMP
    if (!pTempSurface)
    {
        printf("BMP Load Error: %s\n", SDL_GetError());                                                 // sdl get error  
        SDL_Quit();                                                                                     // sdl quit
        return(1);
    }
    //
    int finale_size_h = pTempSurface->h;
    int finale_size_w = pTempSurface->w;
    //
    if (pTempSurface->w > wMax || pTempSurface->h > hMax)
    {
        float ratioW = wMax / pTempSurface->w;
        float ratioH = hMax / pTempSurface->h;
        float ratio = (ratioW < ratioH) ? ratioW : ratioH;
        finale_size_w = (int)(pTempSurface->w * ratio);
        finale_size_h = (int)(pTempSurface->h * ratio);
    }
    //
    pWin = SDL_CreateWindow("BMP Image Loader / Milin project", finale_size_w, finale_size_h, 0);         // sdl create window
    if (!pWin) {
        printf("Window Error: %s\n", SDL_GetError());                                                     // sdl get error
        SDL_DestroySurface(pTempSurface);                                                                 // sdl destroy surface
        SDL_Quit();                                                                                       // sdl quit
        return 1;
    }
    //
    pRender = SDL_CreateRenderer(pWin, NULL);                                                             // sdl create rederer
    pTexture = SDL_CreateTextureFromSurface(pRender, pTempSurface);                                       // sdl create texture from surface
    //
    SDL_DestroySurface(pTempSurface);                                                                     // sdl destroy surface
    //
    while(sigC && loop)
    {
        SDL_Event event;
        while(SDL_PollEvent(&event))                                                                      // sdl poll event
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                loop = false;
            }
        }

        SDL_RenderClear(pRender);                                                                         // sdl render clear
        if (pTexture)
        {
            SDL_RenderTexture(pRender, pTexture, NULL, NULL);                                             // sdl render texture
        }
        SDL_RenderPresent(pRender);                                                                       // sdl render present
    }
    //
    if (pTexture)
        SDL_DestroyTexture(pTexture);                                                                     // sdl destroy texture
    SDL_DestroyRenderer(pRender);                                                                         // sdl destroy renderer
    SDL_DestroyWindow(pWin);                                                                              // sdl destroy window
    SDL_Quit();                                                                                           // sdl quit
    //
    return 0;
}