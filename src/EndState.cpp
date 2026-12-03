#include "EndState.h"
#include "Camera.h"
#include "Game.h"
#include "GameData.h"
#include "InputManager.h"
#include "Resources.h"
#include "SpriteRenderer.h"
#include "StageState.h"
#include "Text.h"
#include <SDL3/SDL.h>
#include <string>

EndState::EndState() : State() {
    std::string bgFile = GameData::playerVictory ? "assets/img/Win.png" : "assets/img/Lose.png";
    std::string musicFile = GameData::playerVictory ? "assets/audio/endStateWin.ogg" : "assets/audio/endStateLose.ogg";

    GameObject* bgObj = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bgObj, bgFile);
    bgRenderer->SetCameraFollower(true);
    bgObj->AddComponent(bgRenderer);
    AddObject(bgObj);

    backgroundMusic.Open(musicFile);

    GameObject* textObj = new GameObject();
    Text* text = new Text(
        *textObj,
        "assets/font/neodgm.ttf",
        28,
        Text::BLENDED,
        "Pressione ESPA\xC3\x87O para jogar de novo ou ESC para sair",
        SDL_Color{255, 255, 255, 255},
        0.5f
    );
    textObj->AddComponent(text);
    textObj->box.x = 600.0f - textObj->box.w / 2.0f;
    textObj->box.y = 455.0f - textObj->box.h / 2.0f;
    AddObject(textObj);
}

EndState::~EndState() {
    objectArray.clear();
}

void EndState::LoadAssets() {
    std::string bgFile = GameData::playerVictory ? "assets/img/Win.png" : "assets/img/Lose.png";
    std::string musicFile = GameData::playerVictory ? "assets/audio/endStateWin.ogg" : "assets/audio/endStateLose.ogg";
    Resources::GetImage(bgFile);
    Resources::GetAudio(musicFile);
    Resources::GetFont("assets/font/neodgm.ttf", 28);
}

void EndState::Start() {
    Camera::Unfollow();
    Camera::pos = Vec2(0, 0);
    LoadAssets();
    backgroundMusic.Play();
    StartArray();
    started = true;
}

void EndState::Pause() {
    backgroundMusic.Stop(0);
}

void EndState::Resume() {
    Camera::Unfollow();
    Camera::pos = Vec2(0, 0);
    backgroundMusic.Play();
}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SPACE_KEY)) {
        popRequested = true;
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}
