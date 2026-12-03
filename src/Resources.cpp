#include "Resources.h"
#include "Game.h"
#include <SDL3_image/SDL_image.h>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iostream>
#include <vector>

//inicializao doq eh estatico fora da classe
std::unordered_map<std::string, std::shared_ptr<SDL_Texture>> Resources::imageTable;
std::unordered_map<std::string, std::shared_ptr<MIX_Audio>> Resources::audioTable;
std::unordered_map<std::string, std::shared_ptr<TTF_Font>> Resources::fontTable;

template <typename T>
static void ClearUnusedEntries(std::unordered_map<std::string, std::shared_ptr<T>>& table) {
    for (auto it = table.begin(); it != table.end(); ) {
        if (!it->second || it->second.use_count() == 1) {
            it = table.erase(it);
        } else {
            ++it;
        }
    }
}

std::shared_ptr<SDL_Texture> Resources::GetImage(std::string file) {
    auto it = imageTable.find(file);
    
    if (it == imageTable.end()) {
        SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
        SDL_Texture* texture = IMG_LoadTexture(renderer, file.c_str());
        
        if (texture == nullptr) {
            std::cerr << "Erro ao carregar textura: " << SDL_GetError() << std::endl;
            return nullptr;
        }
        
        std::shared_ptr<SDL_Texture> sharedTex(texture, [](SDL_Texture* t) {
            if (t != nullptr) {
                SDL_DestroyTexture(t);
            }
        });
        imageTable[file] = sharedTex;
        return sharedTex;
    }
    
    //se ja existe retorna o ponteiro do cache
    return it->second;
}

std::shared_ptr<MIX_Audio> Resources::GetAudio(std::string file) {
    auto it = audioTable.find(file);

    if (it == audioTable.end()) {
        MIX_Mixer* mixer = Game::GetInstance().GetMixer();
        MIX_Audio* audio = MIX_LoadAudio(mixer, file.c_str(), true);

        if (audio == nullptr) {
            // Fallback for RIFF/WAVE files whose RIFF size header is slightly smaller than fileSize - 8 (e.g. PumpAction.mp3)
            std::ifstream f(file, std::ios::binary | std::ios::ate);
            if (f.is_open()) {
                std::streamsize size = f.tellg();
                if (size >= 12) {
                    f.seekg(0, std::ios::beg);
                    std::vector<uint8_t> buf(static_cast<size_t>(size));
                    if (f.read(reinterpret_cast<char*>(buf.data()), size) &&
                        std::memcmp(buf.data(), "RIFF", 4) == 0 &&
                        std::memcmp(buf.data() + 8, "WAVE", 4) == 0) {
                        uint32_t fixedRiffSize = static_cast<uint32_t>(buf.size() - 8);
                        std::memcpy(buf.data() + 4, &fixedRiffSize, sizeof(uint32_t));
                        SDL_IOStream* io = SDL_IOFromConstMem(buf.data(), buf.size());
                        if (io != nullptr) {
                            audio = MIX_LoadAudio_IO(mixer, io, true, true);
                        }
                    }
                }
            }
        }

        if (audio == nullptr) {
            std::cerr << "Erro ao carregar audio: " << SDL_GetError() << std::endl;
            return nullptr;
        }
        
        std::shared_ptr<MIX_Audio> sharedAudio(audio, [](MIX_Audio* a) {
            if (a != nullptr) {
                MIX_DestroyAudio(a);
            }
        });
        audioTable[file] = sharedAudio;
        return sharedAudio;
    }
    
    return it->second;
}

std::shared_ptr<TTF_Font> Resources::GetFont(std::string file, int size) {
    std::string key = file + std::to_string(size);
    auto it = fontTable.find(key);

    if (it == fontTable.end()) {
        TTF_Font* font = TTF_OpenFont(file.c_str(), static_cast<float>(size));

        if (font == nullptr) {
            std::cerr << "Erro ao carregar fonte: " << SDL_GetError() << std::endl;
            return nullptr;
        }

        std::shared_ptr<TTF_Font> sharedFont(font, [](TTF_Font* f) {
            if (f != nullptr) {
                TTF_CloseFont(f);
            }
        });
        fontTable[key] = sharedFont;
        return sharedFont;
    }

    return it->second;
}

void Resources::ClearImages() {
    ClearUnusedEntries(imageTable);
}

void Resources::ClearAudios() {
    ClearUnusedEntries(audioTable);
}

void Resources::ClearFonts() {
    ClearUnusedEntries(fontTable);
}

void Resources::ClearAll() {
    ClearImages();
    ClearAudios();
    ClearFonts();
}