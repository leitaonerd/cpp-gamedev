#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>
#include <SDL3_ttf/SDL_ttf.h>

class Resources {
private:
    static std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> imageTable;
    static std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> audioTable;
    static std::unordered_map<std::string, std::shared_ptr<TTF_Font>> fontTable;

public:
    static std::shared_ptr<SDL_Texture> GetImage(std::string file);
    static void ClearImages();

    static std::shared_ptr<MIX_Audio> GetAudio(std::string file);
    static void ClearAudios();

    static std::shared_ptr<TTF_Font> GetFont(std::string file, int size);
    static void ClearFonts();

    static void ClearAll();
};