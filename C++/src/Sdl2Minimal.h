#pragma once

// Минимальный ABI-совместимый набор объявлений SDL2.
//
// Он нужен только для сборки без пакета libsdl2-dev, когда в системе
// есть runtime-библиотека libSDL2-2.0.so.0, но нет заголовков.
// Если установлены полноценные заголовки SDL2, используется <SDL2/SDL.h>.

#include <cstdint>

extern "C" {

typedef struct SDL_Window SDL_Window;
typedef struct SDL_Renderer SDL_Renderer;

typedef uint8_t Uint8;
typedef uint16_t Uint16;
typedef uint32_t Uint32;
typedef int32_t Sint32;

typedef struct SDL_Rect {
    int x;
    int y;
    int w;
    int h;
} SDL_Rect;

typedef struct SDL_Keysym {
    Sint32 scancode;
    Sint32 sym;
    Uint16 mod;
    Uint32 unused;
} SDL_Keysym;

typedef struct SDL_KeyboardEvent {
    Uint32 type;
    Uint32 timestamp;
    Uint32 windowID;
    Uint8 state;
    Uint8 repeat;
    Uint8 padding2;
    Uint8 padding3;
    SDL_Keysym keysym;
} SDL_KeyboardEvent;

typedef union SDL_Event {
    Uint32 type;
    Uint8 padding[56];
    void* paddingPtr;
} SDL_Event;

enum {
    SDL_INIT_VIDEO = 0x00000020u,
    SDL_WINDOWPOS_CENTERED = 0x2FFF0000,
    SDL_WINDOW_SHOWN = 0x00000004u,
    SDL_WINDOW_RESIZABLE = 0x00000020u,
    SDL_RENDERER_ACCELERATED = 0x00000002u,
    SDL_QUIT = 0x100,
    SDL_KEYDOWN = 0x300,
    SDLK_ESCAPE = 27,
    SDLK_SPACE = 32,
    SDLK_c = 99,
    SDLK_p = 112,
    SDLK_q = 113,
    SDLK_r = 114,
    SDLK_s = 115,
    SDLK_u = 117
};

int SDL_Init(Uint32 flags);
const char* SDL_GetError(void);

SDL_Window* SDL_CreateWindow(const char* title, int x, int y, int w, int h,
                             Uint32 flags);
void SDL_SetWindowMinimumSize(SDL_Window* window, int min_w, int min_h);
void SDL_SetWindowTitle(SDL_Window* window, const char* title);
void SDL_GetWindowSize(SDL_Window* window, int* w, int* h);

SDL_Renderer* SDL_CreateRenderer(SDL_Window* window, int index, Uint32 flags);
int SDL_SetRenderDrawColor(SDL_Renderer* renderer, Uint8 r, Uint8 g, Uint8 b,
                           Uint8 a);
int SDL_RenderClear(SDL_Renderer* renderer);
int SDL_RenderFillRect(SDL_Renderer* renderer, const SDL_Rect* rect);
void SDL_RenderPresent(SDL_Renderer* renderer);

int SDL_PollEvent(SDL_Event* event);
void SDL_Delay(Uint32 ms);

void SDL_DestroyRenderer(SDL_Renderer* renderer);
void SDL_DestroyWindow(SDL_Window* window);
void SDL_Quit(void);

}  // extern "C"
