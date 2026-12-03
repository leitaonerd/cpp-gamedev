#include "TitleState.h"
#include "Camera.h"
#include "Game.h"
#include "InputManager.h"
#include "Resources.h"
#include "SpriteRenderer.h"
#include "StageState.h"
#include "Text.h"
#include <SDL3/SDL.h>

TitleState::TitleState() : State() {
    GameObject* bgObj = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bgObj, "assets/img/Title.png");
    bgRenderer->SetCameraFollower(true);
    bgObj->AddComponent(bgRenderer);
    AddObject(bgObj);

    GameObject* textObj = new GameObject();
    Text* text = new Text(
        *textObj,
        "assets/font/neodgm.ttf",
        32,
        Text::BLENDED,
        "Pressione ESPA\xC3\x87O para continuar",
        SDL_Color{255, 255, 255, 255},
        0.5f
    );
    textObj->AddComponent(text);
    textObj->box.x = 600.0f - textObj->box.w / 2.0f;
    textObj->box.y = 440.0f - textObj->box.h / 2.0f;
    AddObject(textObj);
}

TitleState::~TitleState() {
    objectArray.clear();
}

void TitleState::LoadAssets() {
    Resources::GetImage("assets/img/Title.png");
    Resources::GetFont("assets/font/neodgm.ttf", 32);
}

void TitleState::Start() {
    Camera::Unfollow();
    Camera::pos = Vec2(0, 0);
    LoadAssets();
    StartArray();
    started = true;
}

void TitleState::Pause() {}

void TitleState::Resume() {
    Camera::Unfollow();
    Camera::pos = Vec2(0, 0);
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested() || input.KeyPress(ESCAPE_KEY)) {
        quitRequested = true;
    }

    if (input.KeyPress(SPACE_KEY)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() {
    RenderArray();
}
