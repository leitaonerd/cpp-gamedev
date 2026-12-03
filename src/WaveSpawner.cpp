#include "WaveSpawner.h"
#include "GameObject.h"
#include "Zombie.h"
#include "Game.h"
#include "Camera.h"
#include "AIController.h"
#include <algorithm>
#include <cstdlib> // Para rand()
#include <cmath>

WaveSpawner::WaveSpawner(GameObject& associated) 
    : Component(associated), zombieCounter(0), currentWave(0) {
    
    waves.push_back(Wave(3, 2.0f)); // Wave 0: 3 zumbis, 1 a cada 2 seg
    waves.push_back(Wave(5, 1.5f)); // Wave 1: 5 zumbis, 1 a cada 1.5 seg
    waves.push_back(Wave(10, 1.0f)); // Wave 2: 10 zumbis, 1 a cada 1 seg
}

void WaveSpawner::Update(float dt) {
    if (currentWave >= waves.size()) {
        associated.RequestDelete();
        return;
    }

    zombieCooldownTimer.Update(dt);

    Wave& wave = waves[currentWave];

    if (zombieCounter < wave.zombies) {
        if (zombieCooldownTimer.Get() >= wave.cooldown) {
            zombieCooldownTimer.Restart();
            
            GameObject* enemyObj = new GameObject();

            // 30% NPC / 70% zumbi (cria primeiro para obter box.w e box.h)
            if (rand() % 100 < 30) {
                AIController* npc = new AIController(*enemyObj);
                enemyObj->AddComponent(npc);
            } else {
                Zombie* zombie = new Zombie(*enemyObj);
                enemyObj->AddComponent(zombie);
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
    } 
    else if (Zombie::zombieCount == 0 && AIController::npcCounter == 0) {
        currentWave++;
        zombieCounter = 0;
    }
}

void WaveSpawner::Render() { }