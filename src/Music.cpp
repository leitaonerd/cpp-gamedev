#include "Music.h"
#include "Game.h"
#include "Resources.h"
#include <iostream>


Music::Music(){
    audio = nullptr;
    track = nullptr;
}

Music::Music(std::string file){
    audio = nullptr;
    track = nullptr;
    Open(file);
}

Music::~Music(){
    if(track){
        Stop(0);
        MIX_DestroyTrack(track);
        track = nullptr;
    }
}

void Music::Play(int times){
    if(IsOpen()){
        SDL_PropertiesID props = SDL_CreateProperties();
        SDL_SetNumberProperty(props, MIX_PROP_PLAY_LOOPS_NUMBER, times);
        
        MIX_PlayTrack(track, props);
        
        SDL_DestroyProperties(props);
    } else{
        std::cerr << "Nenhuma musica carregada. Audio nao pode ser reproduzido" << std::endl;
    }
}

void Music::Stop(int msToStop){
    if(track){
        MIX_StopTrack(track, msToStop);
    }
}

void Music::Open(std::string file){
    if(track != nullptr){
        MIX_StopTrack(track, 0);
        MIX_DestroyTrack(track);
        track = nullptr;
    }

    MIX_Mixer* mixer = Game::GetInstance().GetMixer();

    audio = Resources::GetAudio(file);

    if(audio == nullptr){
        std::cerr << "MIX_LoadAudio Error: " << SDL_GetError() << std::endl;
        return;
    }

    //cria uma track no mixer e faz o assign do arquivo de audio pra ela
    track = MIX_CreateTrack(mixer);
    MIX_SetTrackAudio(track, audio.get());
}

bool Music::IsOpen() {
    return audio != nullptr;
}