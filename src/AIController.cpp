#include "AIController.h"
#include "Character.h"
#include "Bullet.h"
#include "Game.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Collider.h"
#include <algorithm>

int AIController::npcCounter = 0;

AIController::AIController(GameObject& associated,
                           int hp,
                           float moveSpeed,
                           float restDuration,
                           float bulletSpeed,
                           int bulletDamage,
                           float scale)
    : Component(associated),
      state(RESTING),
      hp(hp),
      moveSpeed(moveSpeed),
      restDuration(restDuration),
      bulletSpeed(bulletSpeed),
      bulletDamage(bulletDamage),
      isDead(false) {

    SpriteRenderer* sprite = new SpriteRenderer(associated, "assets/img/NPC.png", 3, 4);
    if (scale != 1.0f) {
        sprite->SetScale(scale, scale);
    }
    associated.AddComponent(sprite);

    Animator* animator = new Animator(associated);
    animator->AddAnimation("walking_right", Animation(0, 9, 0.15f, SDL_FLIP_NONE));
    animator->AddAnimation("walking_left", Animation(0, 9, 0.15f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead_right", Animation(10, 11, 0.15f, SDL_FLIP_NONE));
    animator->AddAnimation("dead_left", Animation(10, 11, 0.15f, SDL_FLIP_HORIZONTAL));
    associated.AddComponent(animator);
    animator->SetAnimation("walking_right");

    associated.AddComponent(new Collider(associated));

    deathSound.Open("assets/audio/Dead.wav");
    hitSound.Open("assets/audio/Hit1.wav");
    
    npcCounter++;
}

AIController::~AIController() {
    npcCounter--;
}

void AIController::Damage(int damage) {
    if (isDead) return;
    hp -= damage;

    if (hp <= 0) {
        isDead = true;
        
        Animator* animator = associated.GetComponent<Animator>();
        if (animator != nullptr) {
            animator->SetAnimation(facingLeft ? "dead_left" : "dead_right");
        }
        deathSound.Play(1);

        Collider* collider = associated.GetComponent<Collider>();
        if (collider != nullptr) {
            associated.RemoveComponent(collider);
        }
    } else {
        hitSound.Play(1);
    }
}

void AIController::NotifyCollision(GameObject& other) {
    if (isDead) return;

    Bullet* hitBullet = other.GetComponent<Bullet>();
    if (hitBullet != nullptr && !hitBullet->targetsPlayer) {
        Damage(hitBullet->GetDamage());
    }
}

void AIController::Update(float dt) {
    if (isDead) {
        deathTimer.Update(dt);
        if (deathTimer.Get() >= 5.0f) {
            associated.RequestDelete();
        }
        return; 
    }

    if (Character::player == nullptr) {
        return; 
    }

    if (state == RESTING) {
        restTimer.Update(dt);
        if (restTimer.Get() >= restDuration) { 
            destination = Character::player->GetAssociated().box.Center();
            state = MOVING;
        }
    } 
    else if (state == MOVING) {
        Vec2 currentPos = associated.box.Center();
        float distance = currentPos.Distance(destination);

        if (distance <= 5.0f) {
            Vec2 playerPos = Character::player->GetAssociated().box.Center();
            float angle = (playerPos - currentPos).Inclination() * (180.0f / 3.14159265f);

            if (playerPos.x < currentPos.x) facingLeft = true;
            else facingLeft = false;
            
            Animator* animator = associated.GetComponent<Animator>();
            if (animator != nullptr) {
                animator->SetAnimation(facingLeft ? "walking_left" : "walking_right");
            }

            GameObject* bulletObj = new GameObject();
            bulletObj->box.x = currentPos.x;
            bulletObj->box.y = currentPos.y;
            
            Bullet* bullet = new Bullet(*bulletObj, angle, bulletSpeed, bulletDamage, 800.0f, true);
            bulletObj->AddComponent(bullet);
            Game::GetInstance().GetCurrentState().AddObject(bulletObj);

            restTimer.Restart();
            state = RESTING;
        } 
        else {
            Vec2 dir = (destination - currentPos).GetNormalized();
            float speed = moveSpeed * dt; 
            associated.box.x += dir.x * speed;
            associated.box.y += dir.y * speed;
            associated.box.x = std::clamp(associated.box.x, 640.0f, 1920.0f - associated.box.w);
            associated.box.y = std::clamp(associated.box.y, 512.0f, 2048.0f - associated.box.h);

            if (dir.x < -0.1f) {
                facingLeft = true;
            } else if (dir.x > 0.1f) {
                facingLeft = false;
            }

            Animator* animator = associated.GetComponent<Animator>();
            if (animator != nullptr) {
                animator->SetAnimation(facingLeft ? "walking_left" : "walking_right");
            }
            if (animator != nullptr) {
                animator->Update(dt);
            }
        }
    }
}

void AIController::Render() {}