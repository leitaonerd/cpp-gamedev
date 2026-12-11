#include "WaveSpawner.h"
#include "GameObject.h"
#include "Zombie.h"
#include "Game.h"
#include "Camera.h"
#include "AIController.h"
#include "Character.h"
#include "Text.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>

WaveSpawner::WaveSpawner(GameObject& associated)
    : Component(associated), zombieCounter(0), currentWave(0), bannerActive(false) {
    // 5 waves com progressão de dificuldade, novos arquétipos e chefe final
    waves.push_back(Wave("WAVE 1 - O COME\xC3\x87O",        4,  1.80f,  0,  0, 25,  0, false));
    waves.push_back(Wave("WAVE 2 - CORRIDA DOS MORTOS",  7,  1.40f, 45,  0, 25,  0, false));
    waves.push_back(Wave("WAVE 3 - EMBOSCADA",           9,  1.20f, 25, 25, 35,  0, false));
    waves.push_back(Wave("WAVE 4 - HORDA IMPLAC\xC3\x81VEL", 12, 0.95f, 30, 25, 20, 20, false));
    waves.push_back(Wave("WAVE 5 - CHEFE FINAL!",       14,  0.85f, 30, 25, 15, 30, true));
}

void WaveSpawner::Start() {
    GameObject* hud = new GameObject();
    Text* hudText = new Text(
        *hud,
        "assets/font/neodgm.ttf",
        24,
        Text::SHADED,
        "WAVE 1/5  |  HP: 100",
        SDL_Color{255, 255, 255, 255}
    );
    hudText->SetCameraFollower(true);
    hud->AddComponent(hudText);
    hud->box.x = 24.0f;
    hud->box.y = 20.0f;
    hudObj = Game::GetInstance().GetCurrentState().AddObject(hud);

    GameObject* banner = new GameObject();
    Text* bannerText = new Text(
        *banner,
        "assets/font/neodgm.ttf",
        32,
        Text::SHADED,
        "",
        SDL_Color{255, 220, 80, 255}
    );
    bannerText->SetCameraFollower(true);
    banner->AddComponent(bannerText);
    bannerObj = Game::GetInstance().GetCurrentState().AddObject(banner);

    if (!waves.empty()) {
        ShowWaveBanner(waves[0].title);
    }
    UpdateHud();
}

void WaveSpawner::ShowWaveBanner(const std::string& text) {
    if (auto b = bannerObj.lock()) {
        Text* bannerText = b->GetComponent<Text>();
        if (bannerText) {
            bannerText->SetText(text);
            b->box.x = 600.0f - b->box.w * 0.5f;
            b->box.y = 76.0f;
            bannerTimer.Restart();
            bannerActive = true;
        }
    }
}

void WaveSpawner::UpdateHud() {
    int hp = (Character::player != nullptr) ? Character::player->GetHp() : 0;
    int displayWave = std::min(currentWave + 1, static_cast<int>(waves.size()));
    std::string hudStr = "WAVE " + std::to_string(displayWave) + "/" + std::to_string(waves.size()) +
                         "  |  HP: " + std::to_string(hp);

    if (hudStr != lastHudText) {
        lastHudText = hudStr;
        if (auto h = hudObj.lock()) {
            Text* hudText = h->GetComponent<Text>();
            if (hudText) {
                hudText->SetText(hudStr);
            }
        }
    }
}

void WaveSpawner::Update(float dt) {
    UpdateHud();

    if (bannerActive) {
        bannerTimer.Update(dt);
        if (bannerTimer.Get() >= 2.8f) {
            bannerActive = false;
            if (auto b = bannerObj.lock()) {
                Text* bannerText = b->GetComponent<Text>();
                if (bannerText) {
                    bannerText->SetText("");
                }
            }
        }
    }

    if (currentWave >= static_cast<int>(waves.size())) {
        associated.RequestDelete();
        return;
    }

    zombieCooldownTimer.Update(dt);

    Wave& wave = waves[currentWave];

    if (zombieCounter < wave.zombies) {
        if (zombieCooldownTimer.Get() >= wave.cooldown) {
            zombieCooldownTimer.Restart();

            GameObject* enemyObj = new GameObject();

            // Primeiro inimigo da wave de chefe é o Zumbi Chefe Gigante
            if (wave.hasBoss && zombieCounter == 0) {
                Zombie* boss = new Zombie(*enemyObj, 600, 65.0f, 1.9f);
                enemyObj->AddComponent(boss);
            } else {
                int roll = rand() % 100;
                int t1 = wave.eliteNpcChance;
                int t2 = t1 + wave.npcChance;
                int t3 = t2 + wave.bruteChance;
                int t4 = t3 + wave.runnerChance;

                if (roll < t1) {
                    // NPC Elite: mais vida, mais rápido, atira com menos pausa e tiro veloz
                    AIController* elite = new AIController(*enemyObj, 200, 175.0f, 1.35f, 380.0f, 15, 1.2f);
                    enemyObj->AddComponent(elite);
                } else if (roll < t2) {
                    // NPC Comum
                    AIController* npc = new AIController(*enemyObj);
                    enemyObj->AddComponent(npc);
                } else if (roll < t3) {
                    // Zumbi Brutamontes (Tanque): maior, lento e resistente (3 tiros)
                    Zombie* brute = new Zombie(*enemyObj, 300, 55.0f, 1.45f);
                    enemyObj->AddComponent(brute);
                } else if (roll < t4) {
                    // Zumbi Corredor: menor e bem mais rápido
                    Zombie* runner = new Zombie(*enemyObj, 100, 135.0f, 0.85f);
                    enemyObj->AddComponent(runner);
                } else {
                    // Zumbi Comum
                    Zombie* zombie = new Zombie(*enemyObj);
                    enemyObj->AddComponent(zombie);
                }
            }

            float minX = 640.0f;
            float maxX = 1920.0f - enemyObj->box.w;
            float minY = 512.0f;
            float maxY = 2048.0f - enemyObj->box.h;

            float viewLeft = Camera::pos.x;
            float viewRight = Camera::pos.x + 1200.0f;
            float viewTop = Camera::pos.y;
            float viewBottom = Camera::pos.y + 900.0f;

            auto isOutsideView = [&](float x, float y) {
                return (x + enemyObj->box.w < viewLeft) ||
                       (x > viewRight) ||
                       (y + enemyObj->box.h < viewTop) ||
                       (y > viewBottom);
            };

            float spawnX = minX;
            float spawnY = minY;
            bool foundValid = false;
            for (int attempt = 0; attempt < 64; attempt++) {
                float randomAngle = (rand() % 360) * (3.14159f / 180.0f);
                float spawnDistance = 520.0f + static_cast<float>(rand() % 281); // 520..800 px (fora da tela)
                spawnX = (Camera::pos.x + 600.0f) + (std::cos(randomAngle) * spawnDistance) - (enemyObj->box.w * 0.5f);
                spawnY = (Camera::pos.y + 450.0f) + (std::sin(randomAngle) * spawnDistance) - (enemyObj->box.h * 0.5f);
                if (spawnX >= minX && spawnX <= maxX &&
                    spawnY >= minY && spawnY <= maxY &&
                    isOutsideView(spawnX, spawnY)) {
                    foundValid = true;
                    break;
                }
            }
            if (!foundValid) {
                struct Strip { float x0, x1, y0, y1; };
                std::vector<Strip> strips;
                if (minY <= viewTop - enemyObj->box.h - 1.0f) {
                    strips.push_back({minX, maxX, minY, viewTop - enemyObj->box.h - 1.0f});
                }
                if (viewBottom + 1.0f <= maxY) {
                    strips.push_back({minX, maxX, viewBottom + 1.0f, maxY});
                }
                if (minX <= viewLeft - enemyObj->box.w - 1.0f) {
                    strips.push_back({minX, viewLeft - enemyObj->box.w - 1.0f, minY, maxY});
                }
                if (viewRight + 1.0f <= maxX) {
                    strips.push_back({viewRight + 1.0f, maxX, minY, maxY});
                }

                if (!strips.empty()) {
                    const Strip& s = strips[rand() % strips.size()];
                    float rx = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                    float ry = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
                    spawnX = s.x0 + rx * (s.x1 - s.x0);
                    spawnY = s.y0 + ry * (s.y1 - s.y0);
                } else {
                    spawnX = std::clamp(spawnX, minX, maxX);
                    spawnY = std::clamp(spawnY, minY, maxY);
                }
            }
            enemyObj->box.x = spawnX;
            enemyObj->box.y = spawnY;

            Game::GetInstance().GetCurrentState().AddObject(enemyObj);

            zombieCounter++;
        }
    } else if (Zombie::zombieCount == 0 && AIController::npcCounter == 0) {
        currentWave++;
        zombieCounter = 0;

        if (currentWave < static_cast<int>(waves.size())) {
            if (Character::player != nullptr) {
                Character::player->Heal(25);
            }
            ShowWaveBanner(waves[currentWave].title + " (+25 HP)");
            UpdateHud();
        }
    }
}

void WaveSpawner::Render() {}
