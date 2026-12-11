#pragma once
#include "Component.h"
#include "Timer.h"
#include "Vec2.h"
#include "Sound.h"

class AIController : public Component {
private:
    enum AIState { MOVING, RESTING };
    AIState state;
    Timer restTimer;
    Vec2 destination;

    int hp;
    float moveSpeed;
    float restDuration;
    float bulletSpeed;
    int bulletDamage;
    bool isDead;
    bool facingLeft = false;
    Timer deathTimer;
    Sound deathSound;
    Sound hitSound;

public:
    static int npcCounter; 

    AIController(GameObject& associated,
                 int hp = 100,
                 float moveSpeed = 150.0f,
                 float restDuration = 2.0f,
                 float bulletSpeed = 300.0f,
                 int bulletDamage = 10,
                 float scale = 1.0f);
    ~AIController();

    void Update(float dt) override;
    void Render() override;
    
    void NotifyCollision(GameObject& other) override;
    void Damage(int damage);
};