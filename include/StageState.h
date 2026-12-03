#pragma once
#include "State.h"
#include "TileSet.h"
#include "Music.h"
#include <memory>

class StageState : public State {
    private:
        TileSet* tileSet;
        Music backgroundMusic;
        std::weak_ptr<GameObject> waveSpawner;
        std::weak_ptr<GameObject> player;

    public:
        StageState();
        ~StageState();

        void LoadAssets() override;
        void Update(float dt) override;
        void Render() override;

        void Start() override;
        void Pause() override;
        void Resume() override;
};
