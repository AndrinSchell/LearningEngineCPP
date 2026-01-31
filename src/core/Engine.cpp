#include "Engine.h"

Engine::Engine(/* args */)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) 
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    if(!initWinow())
        running = false;
    if(!initRenderer())
        running = false;

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);

    auto &reg = activeWorld.getRegistry();
    auto e = reg.create();
    activeWorld.add<UI_WindowComponent>(e, "DEBUG");
    activeWorld.add<UI_TextComponent>(e, "Hello world");
    

}

bool Engine::initWinow()
{
    window = SDL_CreateWindow(
        "SDL2 Hello World",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN
    );
    if (window == nullptr) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
}

bool Engine::initRenderer()
{
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    if (renderer == nullptr) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
}

void Engine::handleEvents()
{
    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL2_ProcessEvent(&event);
        if (event.type == SDL_QUIT) 
            running = false;

        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
            running = false;
    }
}

void Engine::run()
{
    while (running)
    {
        frameStartTick = SDL_GetTicks();
        handleEvents();

        ImGui_ImplSDLRenderer2_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        // Update Functions
        activeWorld.update();
        activeWorld.fixedUpdate(deltaTime);
        activeWorld.render();

        ImGui::Render();
        ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        deltaTime = SDL_GetTicks64() - frameStartTick; 
        if(deltaTime < targetDelta)
            SDL_Delay(targetDelta - deltaTime);
        deltaTime = SDL_GetTicks64() - frameStartTick;   
    }
    
}

Engine::~Engine()
{
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}