#include "StageState.h"
#include "SpriteRenderer.h"
#include "Zombie.h"
#include "TileMap.h"
#include "TileSet.h"
#include "InputManager.h"
#include "Camera.h"
#include "Character.h"
#include "Gun.h"
#include "PlayerController.h"
#include "Collider.h"
#include "Collision.h"
#include "WaveSpawner.h"
#include "AIController.h"
#include "Resources.h"
#include "Game.h"
#include "GameData.h"
#include "EndState.h"
#include <SDL3/SDL.h>

StageState::StageState() : State(), tileSet(nullptr) {
    GameObject* bgObj = new GameObject();
    SpriteRenderer* bgRenderer = new SpriteRenderer(*bgObj, "assets/img/Background.png");
    bgRenderer->SetCameraFollower(true);
    bgObj->AddComponent(bgRenderer);
    AddObject(bgObj);

    // mapa
    GameObject* mapObj = new GameObject();
    mapObj->box.x = 0;
    mapObj->box.y = 0;

    tileSet = new TileSet(64, 64, "assets/img/Tileset.png");
    TileMap* tileMap = new TileMap(*mapObj, "assets/map/map.txt", tileSet);
    mapObj->AddComponent(tileMap);
    AddObject(mapObj);

    // musica
    backgroundMusic.Open("assets/audio/BGM.wav");

    // player
    GameObject* playerObj = new GameObject();
    playerObj->box.x = 1280.0f;
    playerObj->box.y = 1280.0f;

    Character* character = new Character(*playerObj, "assets/img/Player.png");
    playerObj->AddComponent(character);

    PlayerController* playerController = new PlayerController(*playerObj);
    playerObj->AddComponent(playerController);

    player = AddObject(playerObj);

    GameObject* spawnerObj = new GameObject();
    WaveSpawner* spawner = new WaveSpawner(*spawnerObj);
    spawnerObj->AddComponent(spawner);
    waveSpawner = AddObject(spawnerObj);
}

StageState::~StageState() {
    Camera::Unfollow();
    objectArray.clear();
}

void StageState::LoadAssets() {
    Resources::GetImage("assets/img/Background.png");
    Resources::GetImage("assets/img/Tileset.png");
    Resources::GetImage("assets/img/Player.png");
    Resources::GetImage("assets/img/Gun.png");
    Resources::GetImage("assets/img/Bullet.png");
    Resources::GetImage("assets/img/Enemy.png");
    Resources::GetImage("assets/img/NPC.png");

    Resources::GetAudio("assets/audio/BGM.wav");
    Resources::GetAudio("assets/audio/Dead.wav");
    Resources::GetAudio("assets/audio/Hit0.wav");
    Resources::GetAudio("assets/audio/Hit1.wav");
    Resources::GetAudio("assets/audio/Range.wav");
    Resources::GetAudio("assets/audio/PumpAction.mp3");

    Resources::GetFont("assets/font/neodgm.ttf", 24);
    Resources::GetFont("assets/font/neodgm.ttf", 32);
}

void StageState::Start() {
    LoadAssets();
    if (auto playerPtr = player.lock()) {
        Camera::Follow(playerPtr.get());
        Camera::pos = Vec2(playerPtr->box.Center().x - 600.0f, playerPtr->box.Center().y - 450.0f);
    }
    backgroundMusic.Play();
    StartArray();
    started = true;
}

void StageState::Pause() {
    backgroundMusic.Stop(0);
}

void StageState::Resume() {
    if (auto playerPtr = player.lock()) {
        Camera::Follow(playerPtr.get());
        Camera::pos = Vec2(playerPtr->box.Center().x - 600.0f, playerPtr->box.Center().y - 450.0f);
    }
    backgroundMusic.Play();
}

void StageState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();

    if (input.QuitRequested()) {
        quitRequested = true;
    }
    if (input.KeyPress(ESCAPE_KEY)) {
        popRequested = true;
    }

    Camera::Update(dt);
    UpdateArray(dt);

    for (size_t i = 0; i < objectArray.size(); i++) {
        Collider* colliderA = objectArray[i]->GetComponent<Collider>();
        if (!colliderA) continue;

        // j = i + 1 garante que cada par (A,B) é testado apenas uma vez e previne testar (A,A)
        for (size_t j = i + 1; j < objectArray.size(); j++) {
            Collider* colliderB = objectArray[j]->GetComponent<Collider>();
            if (!colliderB) continue;

            float angleRadA = objectArray[i]->GetAngleDeg() * (3.14159265359f / 180.0f);
            float angleRadB = objectArray[j]->GetAngleDeg() * (3.14159265359f / 180.0f);

            if (Collision::IsColliding(colliderA->box, colliderB->box, angleRadA, angleRadB)) {
                objectArray[i]->NotifyCollision(*objectArray[j]);
                objectArray[j]->NotifyCollision(*objectArray[i]);
            }
        }
    }

    for (int i = 0; i < static_cast<int>(objectArray.size()); i++) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
            i--;
        }
    }

    if (!popRequested && !quitRequested) {
        if (Character::player == nullptr) {
            GameData::playerVictory = false;
            popRequested = true;
            Game::GetInstance().Push(new EndState());
        } else if (waveSpawner.expired() && Zombie::zombieCount == 0 && AIController::npcCounter == 0) {
            GameData::playerVictory = true;
            popRequested = true;
            Game::GetInstance().Push(new EndState());
        }
    }
}

void StageState::Render() {
    RenderArray();
}
