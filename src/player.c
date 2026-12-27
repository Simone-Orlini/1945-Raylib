#include <stdio.h>
#include <math.h>
#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
#include "bullet.h"
#include "entity.h"
#include "enemy.h"
#include "list.h"
#include "player.h"
#include "utilities.h"

void InitPlayer(Player* p, float moveSpeed, Vector2 startPosition, Vector2 dimensions, float fireRate)
{
    p->Entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);
    p->FireRate = fireRate;
    p->ShootSound = LoadSound("assets/audio/Laser_Shoot27.wav");
    p->__timeToShoot = 0;
    p->Invicibility = 3.0f;
    p->__invincibilityTimer = 0;
    p->IsInvincible = false;
    p->IsShooting = false;
    SetSoundVolume(p->ShootSound, 0.1f);
    p->Health = 3;

    SetEntityOwner(&p->Entity, p);
}

void HandlePlayerInput(Player* p)
{
    p->Entity.direction = Vector2Normalize(GetInputDirection());
    
    if(GetPlayerShot() && p->__timeToShoot <= 0)
    {
        p->IsShooting = true;
    }
    else
    {
        p->IsShooting = false;
    }
}

void PlayerCheckEnemyCollision(Player* p, List* enemies)
{
    int enemiesLen = enemies->length;

    if(enemiesLen <= 0) return;

    for(int i = enemiesLen - 1; i >= 0; ++i)
    {
        Bullet* b = GetListItem(enemies, i);
        Collision coll = {0};
        bool result = CheckEntityCollision(&p->Entity, &b->Entity, &coll);

        if(result)
        {
            --p->Health;
            p->IsInvincible = true;
            p->__invincibilityTimer = p->Invicibility;
            puts("Player hit!");
            printf("Invincibility: %d", p->IsInvincible);
        }

        return;
    }
}

void PlayerCheckBulletCollision(Player* p, List* enemyBullets)
{
    int bulletsLen = enemyBullets->length;

    // printf("Bullets length: %d\n", bulletsLen);

    if(bulletsLen <= 0) return;

    for(int i = bulletsLen - 1; i <= bulletsLen; ++i)
    {
        Bullet* b = GetListItem(enemyBullets, i);
        Collision coll = {0};
        bool result = CheckEntityCollision(&p->Entity, &b->Entity, &coll);

        // printf("Player-bullet collision result: %d\n", result);

        if(result)
        {
            --p->Health;
            b->IsShot = false;
            p->IsInvincible = true;
            p->__invincibilityTimer = p->Invicibility;
            puts("Player hit!");
        }

        return;
    }
}

void UpdatePlayer(Player* p)
{
    UpdateEntity(&p->Entity);

    if(p->__timeToShoot > 0)
    {
        p->__timeToShoot -= GetFrameTime();
    }
    if(p->IsInvincible)
    {
        p->__invincibilityTimer -= GetFrameTime();

        if(p->__invincibilityTimer <= 0)
        {
            p->IsInvincible = false;
        }
    }

    p->Entity.position.x = Clamp(p->Entity.position.x, p->Entity.dimensions.x * p->Entity.pivot.x, GetScreenWidth() - p->Entity.dimensions.x * (1 - p->Entity.pivot.x));
    p->Entity.position.y = Clamp(p->Entity.position.y, p->Entity.dimensions.y * p->Entity.pivot.y, GetScreenHeight() - p->Entity.dimensions.y * (1 - p->Entity.pivot.y));
    p->Entity.collider.x = p->Entity.position.x - p->Entity.dimensions.x * (1 - p->Entity.pivot.x);
    p->Entity.collider.y = p->Entity.position.y - p->Entity.dimensions.y * (1 - p->Entity.pivot.y);
}

void PlayerShoot(Player* p, Bullet* b)
{
    if(p->__timeToShoot <= 0)
    {
        Vector2 shootPosition = (Vector2){p->Entity.position.x, p->Entity.position.y - (p->Entity.dimensions.y * p->Entity.pivot.y)};
        // printf("Shoot position: {%f, %f}\n", shootPosition.x, shootPosition.y);
        ShootBullet(b, shootPosition);
        p->__timeToShoot = p->FireRate;
        p->IsShooting = false;
        PlaySound(p->ShootSound);
    }
}

void DrawPlayer(Player* p)
{
    if(p->IsInvincible)
    {
        if(fmodf(p->__invincibilityTimer, 0.08f) < (0.08f * 0.5f))
        {
            DrawEntity(&p->Entity);
        }
        return;
    }

    DrawEntity(&p->Entity);
}

void DestroyPlayer(Player* p)
{
    UnloadSound(p->ShootSound);
    DestroyEntity(&p->Entity);
}