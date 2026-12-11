#pragma once
#include "Component.h"
#include "Sound.h"
#include "Timer.h"

class Zombie : public Component {
private:
    int hitpoints;
    float moveSpeed;
    bool isDead = false;
    bool facingLeft = false;
    Timer deathTimer;
    Sound deathSound;
    Sound hitSound;

public:
    static int zombieCount;

    Zombie(GameObject& associated, int hp = 100, float moveSpeed = 80.0f, float scale = 1.0f);
    ~Zombie();
    
    void Damage(int damage);
    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GameObject& other) override;
};