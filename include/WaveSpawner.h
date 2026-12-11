#pragma once
#include "Component.h"
#include "Timer.h"
#include <memory>
#include <string>
#include <vector>

class Wave {
public:
    std::string title;
    int zombies;
    float cooldown;
    int runnerChance;
    int bruteChance;
    int npcChance;
    int eliteNpcChance;
    bool hasBoss;

    Wave(std::string title,
         int zombies,
         float cooldown,
         int runnerChance = 0,
         int bruteChance = 0,
         int npcChance = 30,
         int eliteNpcChance = 0,
         bool hasBoss = false)
        : title(title),
          zombies(zombies),
          cooldown(cooldown),
          runnerChance(runnerChance),
          bruteChance(bruteChance),
          npcChance(npcChance),
          eliteNpcChance(eliteNpcChance),
          hasBoss(hasBoss) {}
};

class WaveSpawner : public Component {
private:
    int zombieCounter;
    int currentWave;
    Timer zombieCooldownTimer;
    Timer bannerTimer;
    bool bannerActive;
    std::vector<Wave> waves;

    std::weak_ptr<GameObject> hudObj;
    std::weak_ptr<GameObject> bannerObj;
    std::string lastHudText;

    void ShowWaveBanner(const std::string& text);
    void UpdateHud();

public:
    WaveSpawner(GameObject& associated);
    void Start() override;
    void Update(float dt) override;
    void Render() override;
};
