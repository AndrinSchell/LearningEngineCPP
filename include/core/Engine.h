#include <iostream>
#include "SDL.h"
#include "imgui.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_sdlrenderer2.h"

class Engine
{
private:

    bool initWinow();
    SDL_Window* window;
    bool initRenderer();
    SDL_Renderer* renderer;


    bool running = true;

    void handleEvents();
    SDL_Event event;

    const int targetFps = 60;
    float targetDelta = (1000.0f / targetFps);
    int deltaTime = 1;
    Uint64 frameStartTick;

public:
    Engine(/* args */);
    ~Engine();
    void run();
};


