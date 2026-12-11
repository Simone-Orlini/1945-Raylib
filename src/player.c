#include "raylib.h"
#include "raymath.h"
#include "inputHandler.h"
#include "bullet.h"
#include "entity.h"
#include "player.h"

void InitPlayer(Player* p, float moveSpeed, Vector2 startPosition, Vector2 dimensions, float fireRate)
{
    p->entity = CreateEntity(moveSpeed, startPosition, dimensions, BLACK);
    p->FireRate = fireRate;
    p->shootSound = LoadSound("assets/audio/Laser_Shoot27.wav");
    p->__timeToShoot = 0;
    p->IsShooting = false;
    SetSoundVolume(p->shootSound, 0.1f);
    p->health = 3;
}

void HandlePlayerInput(Player* p)
{
    p->entity.direction = Vector2Normalize(GetInputDirection());
    
    if(GetPlayerShot() && p->__timeToShoot <= 0)
    {
        p->IsShooting = true;
    }
    else
    {
        p->IsShooting = false;
    }
}

void UpdatePlayer(Player* p)
{
    UpdateEntity(&p->entity);

    if(p->__timeToShoot > 0)
    {
        p->__timeToShoot -= GetFrameTime();
    }

    p->entity.position.x = Clamp(p->entity.position.x, p->entity.dimensions.x * p->entity.pivot.x, GetScreenWidth() - p->entity.dimensions.x * (1 - p->entity.pivot.x));
    p->entity.position.y = Clamp(p->entity.position.y, p->entity.dimensions.y * p->entity.pivot.y, GetScreenHeight() - p->entity.dimensions.y * (1 - p->entity.pivot.y));
    p->entity.collider.x = p->entity.position.x - p->entity.dimensions.x * (1 - p->entity.pivot.x);
    p->entity.collider.y = p->entity.position.y - p->entity.dimensions.y * (1 - p->entity.pivot.y);
}

void PlayerShoot(Player* p, Bullet* b)
{
    if(p->__timeToShoot <= 0)
    {
        Vector2 shootPosition = (Vector2){p->entity.position.x, p->entity.position.y - (p->entity.dimensions.y * p->entity.pivot.y)};
        // printf("Shoot position: {%f, %f}\n", shootPosition.x, shootPosition.y);
        ShootBullet(b, shootPosition);
        p->__timeToShoot = p->FireRate;
        p->IsShooting = false;
        PlaySound(p->shootSound);
    }
}

void DrawPlayer(Player* p)
{
    DrawEntity(&p->entity);
}

void DestroyPlayer(Player* p)
{
    UnloadSound(p->shootSound);
    DestroyEntity(&p->entity);
}