#include <SDL2/SDL.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
int prevXpixel[5000] = {0};
int prevYpixel[5000] = {0};
int pixelCount = 0;

void DrawPixel(SDL_Renderer* renderer, int x, int y) {
    if (pixelCount < 5000) {
        prevXpixel[pixelCount] = x;
        prevYpixel[pixelCount] = y;
        pixelCount++;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 0; i < pixelCount; i++) {
        SDL_RenderDrawPoint(renderer, prevXpixel[i], prevYpixel[i]);
    }

    SDL_RenderPresent(renderer);
}


int rand_in_range(int min, int max) {
    return min + rand() % (max - min + 1);
}

void DDAline(SDL_Renderer *renderer , int x1 , int x2 , int y1 , int y2){
    float dx = x2 - x1;
    float dy = y2 - y1;
    float steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);

    float m = (float)(y2 - y1) / (x2 - x1);

    float x = x1;
    float y = y1;
    if(m < 1){
    for (int i = 0; i <= steps; i++) {
            DrawPixel(renderer, round(x), round(y));
            printf("Step %d: x = %.2f, y = %.2f\n", i, x, y);
            x += 1;
            y += m;
            usleep(100000);
        }
    }
    else if(m > 1){
        for (int i = 0; i <= steps; i++) {
            DrawPixel(renderer, round(x), round(y));
            printf("Step %d: x = %.2f, y = %.2f\n", i, x, y);
            x += 1/m;
            y += 1;
            usleep(100000);
        }

    }
}






int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return 1;
    }
    SDL_Window *window = SDL_CreateWindow("Canvas", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1000, 1000, SDL_WINDOW_SHOWN);
    if (!window) {
        SDL_Log("Unable to create window: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_Log("Unable to create renderer: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_RenderSetScale(renderer, 20, 20);




    


    int x1 = 0;
    int x2 = 40;
    int y1 = 0;
    int y2 = 25;
    if (x1 == x2) { // Vertical line
        if (y1 == y2) {
            DrawPixel(renderer, x1, y1); // Single point
        } else {
            for (int i = y1; i <= y2; i++) {
                DrawPixel(renderer, x1, i);
                usleep(50000);
            }
        }
    } 
    else if (y1 == y2) { // Horizontal line
        for (int i = x1; i <= x2; i++) {
            DrawPixel(renderer, i, y1);
            usleep(50000);
        }
    }
    else if (x2 == y2){
        for (int i = x1; i < x2; i++){
            DrawPixel(renderer , i , i);
            usleep(10000);
        }
        
    }
    
    else { // Diagonal or sloped line
        DDAline(renderer , x1 ,x2 , y1 , y2);
    }



    

    int running = 1;
    SDL_Event event;

    while (running) {
        // Poll for events
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0; // Exit if the window is closed
            }
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                running = 0; // Exit if the Escape key is pressed
            }
        }
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
