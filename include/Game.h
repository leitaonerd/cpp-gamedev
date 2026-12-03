#pragma once
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include <stack>
#include <memory>
#include "State.h"

class Game {
    private:
        //Atributos
        Uint64 frameStart; // Em SDL3, SDL_GetTicks retorna Uint64
        float dt;

        static Game* instance;

        State* storedState;
        SDL_Window* window;
        SDL_Renderer* renderer;
        MIX_Mixer* mixer;
        std::stack<std::unique_ptr<State>> stateStack;

        void CalculateDeltaTime();

    public:
        //Construtor e Destrutor
        Game(std::string title, int width, int height);
        ~Game();

        //Metodos
        static Game& GetInstance();
        SDL_Renderer* GetRenderer();
        MIX_Mixer* GetMixer();
        State& GetCurrentState();

        void Push(State* state);
        void Run();

        float GetDeltaTime();
};