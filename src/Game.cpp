#include "Game.h"
#include "InputManager.h"
#include "Resources.h"
#include <SDL3_image/SDL_image.h>
#include <iostream>
#include <cstdlib>
#include <ctime>

Game* Game::instance = nullptr;

Game& Game::GetInstance(){
    if(instance == nullptr){
        instance = new Game("Rafael Medeiros de Alencar - 241020760", 1200, 900);
    }
    return *instance;
}

Game::Game(std::string title, int width, int height)
    : frameStart(0), dt(0.0f), storedState(nullptr), window(nullptr), renderer(nullptr), mixer(nullptr) {
    srand(time(NULL));
    if(instance != nullptr){
        std::cerr << "Erro na lógica do jogo. Instância de jogo já existe" << std::endl;
        return;
    }
    instance = this;

    //core SDL3 subsystems
    if(!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)){
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
    }

    if (!MIX_Init()) {
        std::cerr << "MIX_Init Error: " << SDL_GetError() << std::endl;
    }

    //SDL3_mixer device
    mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
    if(mixer == nullptr){
        std::cerr << "Mixer Error: " << SDL_GetError() << std::endl;
    }

    if (!TTF_Init()) {
        std::cerr << "TTF_Init Error: " << SDL_GetError() << std::endl;
    }

    //SDL3 window
    window = SDL_CreateWindow(title.c_str(), width, height, 0);
    if(window == nullptr){
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
    }
    //SDL3 renderer
    renderer = SDL_CreateRenderer(window, nullptr);
    if(renderer == nullptr){
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
    }
}

Game::~Game(){
    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }
    while (!stateStack.empty()) {
        stateStack.pop();
    }
    Resources::ClearAll();

    TTF_Quit();
    if(mixer) {
        MIX_DestroyMixer(mixer);
        mixer = nullptr;
    }
    MIX_Quit();
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();

    if (instance == this) {
        instance = nullptr;
    }
}

State& Game::GetCurrentState(){
    return *stateStack.top();
}

SDL_Renderer* Game::GetRenderer(){
    return renderer;
}

MIX_Mixer* Game::GetMixer(){
    return mixer;
}

void Game::Push(State* state) {
    if (storedState != nullptr) {
        delete storedState;
    }
    storedState = state;
}

void Game::CalculateDeltaTime() {
    Uint64 currentTime = SDL_GetTicks();
    dt = (currentTime - frameStart) / 1000.0f;
    frameStart = currentTime;
}

float Game::GetDeltaTime() {
    return dt;
}

void Game::Run(){
    if (storedState == nullptr) {
        return;
    }

    stateStack.emplace(storedState);
    storedState = nullptr;
    stateStack.top()->Start();

    frameStart = SDL_GetTicks();
    while (!stateStack.empty() && !stateStack.top()->QuitRequested()) {
        if (stateStack.top()->PopRequested()) {
            stateStack.pop();
            Resources::ClearAll();
            if (!stateStack.empty()) {
                stateStack.top()->Resume();
            }
        }

        if (storedState != nullptr) {
            if (!stateStack.empty()) {
                stateStack.top()->Pause();
            }
            stateStack.emplace(storedState);
            storedState = nullptr;
            stateStack.top()->Start();
        }

        if (stateStack.empty()) {
            break;
        }

        CalculateDeltaTime();
        InputManager::GetInstance().Update();
        stateStack.top()->Update(GetDeltaTime());

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        stateStack.top()->Render();
        SDL_RenderPresent(renderer);
        SDL_Delay(33); //30 fps
    }

    if (storedState != nullptr) {
        delete storedState;
        storedState = nullptr;
    }
    while (!stateStack.empty()) {
        stateStack.pop();
    }
    Resources::ClearAll();
}
