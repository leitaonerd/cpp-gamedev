#include "Character.h"
#include "GameObject.h"
#include "Gun.h"
#include "SpriteRenderer.h"
#include "Animator.h"
#include "Animation.h"
#include "Game.h"
#include "Camera.h"
#include "Collider.h"
#include "Bullet.h"
#include "Zombie.h"

Character* Character::player = nullptr;

Character::Character(GameObject& associated, std::string sprite)
    : Component(associated), speed(0, 0), linearSpeed(200.0f), hp(100), facingLeft(false) {
    // sprite do personagem
    SpriteRenderer* renderer = new SpriteRenderer(associated, sprite, 3, 4);
    associated.AddComponent(renderer);


    // animações
    Animator* animator = new Animator(associated);
    animator->AddAnimation("idle_right", Animation(0, 0, 0.0f, SDL_FLIP_NONE));
    animator->AddAnimation("idle_left", Animation(0, 0, 0.0f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("walking_right", Animation(0, 9, 0.1f, SDL_FLIP_NONE));
    animator->AddAnimation("walking_left", Animation(0, 9, 0.1f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(10, 11, 0.0f, SDL_FLIP_NONE));
    associated.AddComponent(animator);
    animator->SetAnimation("idle_right");

    associated.AddComponent(new Collider(associated));

    // registra instância global do jogador
    player = this;
}

Character::~Character() {
    if (player == this) {
        player = nullptr;
    }
    if (Camera::focus == &associated) {
        Camera::Unfollow();
    }
}

void Character::Start() {
    std::weak_ptr<GameObject> charWeak = Game::GetInstance().GetCurrentState().GetObjectPtr(&associated);

    //cria a arma passando a referência válida do Character
    GameObject* gunObj = new GameObject();
    Gun* gunComp = new Gun(*gunObj, charWeak);
    gunObj->AddComponent(gunComp);
    Game::GetInstance().GetCurrentState().AddObject(gunObj);

    //guarda a referência fraca da arma
    std::weak_ptr<GameObject> gunWeak = Game::GetInstance().GetCurrentState().GetObjectPtr(gunObj);
    gun = gunWeak;
}

void Character::Update(float dt) {
    damageCooldown.Update(dt);
    if (hp <= 0) {
        // animação de morte
        Animator* animator = associated.GetComponent<Animator>();
        if (animator) {
            animator->SetAnimation("dead");
        }
        deathTimer.Update(dt);
        if (deathTimer.Get() >= 1.0f) {
            associated.RequestDelete();
        }
        return;
    }

    // consome fila de comandos
    while (!taskQueue.empty()) {
        Command cmd = taskQueue.front();
        taskQueue.pop();

        std::string suffix = facingLeft ? "_left" : "_right";

        if (cmd.type == Command::MOVE) {
            speed = cmd.pos.GetNormalized() * linearSpeed;

            // orienta animação de movimento
            Animator* animator = associated.GetComponent<Animator>();
            if (animator) {
                animator->SetAnimation("walking" + suffix);
            }
        } else if (cmd.type == Command::SHOOT) {
            auto gunObj = gun.lock();
            if (gunObj) {
                Gun* gunComp = gunObj->GetComponent<Gun>();
                if (gunComp) {
                    gunComp->Shoot(cmd.pos);
                }
            }

            Animator* animator = associated.GetComponent<Animator>();
            if (animator) {
                animator->SetAnimation("idle" + suffix);
            }
        }
    }

    // aplica movimento
    associated.box.x += speed.x * dt;
    associated.box.y += speed.y * dt;

    // limita o movimento dentro do retângulo do mapa (640, 512, 1280, 1536)
    if (associated.box.x < 640.0f) {
        associated.box.x = 640.0f;
    } else if (associated.box.x + associated.box.w > 1920.0f) {
        associated.box.x = 1920.0f - associated.box.w;
    }
    if (associated.box.y < 512.0f) {
        associated.box.y = 512.0f;
    } else if (associated.box.y + associated.box.h > 2048.0f) {
        associated.box.y = 2048.0f - associated.box.h;
    }

    // atrito para desacelerar suavemente
    speed.x *= 0.90f;
    speed.y *= 0.90f;

    if (speed.x < -0.1f) {
        facingLeft = true;
    } else if (speed.x > 0.1f) {
        facingLeft = false;
    }

    std::string suffix = facingLeft ? "_left" : "_right";

    Animator* animator = associated.GetComponent<Animator>();
    if (animator) {
        if (speed.Magnitude() >= 1.0f) {
            animator->SetAnimation("walking" + suffix);
        } else {
            animator->SetAnimation("idle" + suffix);
        }
    }
}

void Character::Render() {}

void Character::Issue(Command task) {
    taskQueue.push(task);
}

void Character::NotifyCollision(GameObject& other) {
    Bullet* bullet = other.GetComponent<Bullet>();
    if (bullet != nullptr && bullet->targetsPlayer) {
        hp -= bullet->GetDamage();
    }

    Zombie* zombie = other.GetComponent<Zombie>();
    if (zombie != nullptr && damageCooldown.Get() >= 1.0f) {
        hp -= 20;
        damageCooldown.Restart();
    }
}

int Character::GetHp() const {
    return hp < 0 ? 0 : hp;
}

void Character::Heal(int amount) {
    if (hp > 0) {
        hp += amount;
        if (hp > 100) {
            hp = 100;
        }
    }
}
