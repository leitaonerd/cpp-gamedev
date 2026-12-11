#include "Text.h"
#include "Camera.h"
#include "Game.h"
#include "GameObject.h"
#include "Resources.h"
#include <iostream>

Text::Text(GameObject& associated,
           std::string fontFile,
           int fontSize,
           TextStyle style,
           std::string text,
           SDL_Color color,
           float blinkPeriod)
    : Component(associated),
      font(nullptr),
      texture(nullptr),
      text(text),
      style(style),
      fontFile(fontFile),
      fontSize(fontSize),
      color(color),
      blinkPeriod(blinkPeriod),
      showText(true),
      cameraFollower(false) {
    RemakeTexture();
}

Text::~Text() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
}

void Text::Update(float dt) {
    if (blinkPeriod > 0.0f) {
        blinkTimer.Update(dt);
        if (blinkTimer.Get() >= blinkPeriod) {
            showText = !showText;
            blinkTimer.Restart();
        }
    }
}

void Text::Render() {
    if (texture != nullptr && showText) {
        SDL_FRect clipRect = {0.0f, 0.0f, associated.box.w, associated.box.h};
        SDL_FRect dstRect = {
            associated.box.x - (cameraFollower ? 0.0f : Camera::pos.x),
            associated.box.y - (cameraFollower ? 0.0f : Camera::pos.y),
            associated.box.w,
            associated.box.h
        };
        SDL_RenderTextureRotated(
            Game::GetInstance().GetRenderer(),
            texture,
            &clipRect,
            &dstRect,
            associated.GetAngleDeg(),
            nullptr,
            SDL_FLIP_NONE
        );
    }
}

void Text::SetCameraFollower(bool follow) {
    cameraFollower = follow;
}

void Text::SetText(std::string text) {
    this->text = text;
    RemakeTexture();
}

void Text::SetColor(SDL_Color color) {
    this->color = color;
    RemakeTexture();
}

void Text::SetStyle(TextStyle style) {
    this->style = style;
    RemakeTexture();
}

void Text::SetFontFile(std::string fontFile) {
    this->fontFile = fontFile;
    RemakeTexture();
}

void Text::SetFontSize(int fontSize) {
    this->fontSize = fontSize;
    RemakeTexture();
}

void Text::RemakeTexture() {
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    font = Resources::GetFont(fontFile, fontSize);
    if (font == nullptr || text.empty()) {
        return;
    }

    SDL_Surface* surface = nullptr;
    switch (style) {
        case SOLID:
            surface = TTF_RenderText_Solid(font.get(), text.c_str(), 0, color);
            break;
        case SHADED:
            surface = TTF_RenderText_Shaded(font.get(), text.c_str(), 0, color, SDL_Color{0, 0, 0, 255});
            break;
        case BLENDED:
            surface = TTF_RenderText_Blended(font.get(), text.c_str(), 0, color);
            break;
    }

    if (surface == nullptr) {
        std::cerr << "Erro ao renderizar texto: " << SDL_GetError() << std::endl;
        return;
    }

    texture = SDL_CreateTextureFromSurface(Game::GetInstance().GetRenderer(), surface);
    if (texture == nullptr) {
        std::cerr << "Erro ao criar textura de texto: " << SDL_GetError() << std::endl;
    } else {
        associated.box.w = static_cast<float>(surface->w);
        associated.box.h = static_cast<float>(surface->h);
    }

    SDL_DestroySurface(surface);
}
