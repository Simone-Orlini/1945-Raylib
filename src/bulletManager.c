#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "raylib.h"
#include "bullet.h"
#include "bulletManager.h"
#include "list.h"

void InitBulletManager(BulletManager* bm, int bulletCount)
{
    bm->AvailableBulletCount = bulletCount;
    bm->TotalBullets = bulletCount;
    bm->Bullets = malloc(sizeof(Bullet*) * bulletCount);

    for(int i = 0; i < bulletCount; ++i)
    {
        bm->Bullets[i] = InitBullet(200, (Vector2){0, -1}, (Vector2){11, 22});
    }

    NewList(&bm->ActiveBullets, sizeof(Bullet*));
}

Bullet* PopBullet(BulletManager* bm)
{
    if(bm->AvailableBulletCount <= 0) return NULL;

    int index = bm->AvailableBulletCount - 1;
    
    Bullet* result = bm->Bullets[index];
    bm->Bullets[index] = NULL;
    --bm->AvailableBulletCount;

    return result;
}

bool PushBullet(BulletManager* bm, Bullet* b)
{
    if(bm->AvailableBulletCount == bm->TotalBullets || b == NULL) return false;
    
    ++bm->AvailableBulletCount;
    bm->Bullets[bm->AvailableBulletCount - 1] = b;

    return true;
}

Bullet* BulletManagerActivateBullet(BulletManager* bm)
{
    Bullet* bullet = PopBullet(bm);
    
    if(bullet == NULL) return NULL;

    AddListItem(&bm->ActiveBullets, &bullet);
    // printf("Added new bullet, new list length: %zu\n", bm->ActiveBullets.length);
    return bullet;
}

void BulletManagerDeactivateBullet(BulletManager* bm, int index)
{
    Bullet* b = *(Bullet**)GetListItem(&bm->ActiveBullets, index);
    if(b == NULL) return;
    PushBullet(bm, b);
    RemoveListItem(&bm->ActiveBullets, index);
}

void BulletManagerUpdate(BulletManager* bm)
{
    for(int i = 0; i < bm->ActiveBullets.length; ++i)
    {
        Bullet* b = *(Bullet**)GetListItem(&bm->ActiveBullets, i);

        if(b == NULL) continue;

        if(!b->IsShot)
        {
            BulletManagerDeactivateBullet(bm, i);
            continue;
        }

        UpdateBullet(b);
    }
}

void BulletManagerDraw(BulletManager* bm)
{
    for(int i = 0; i < bm->ActiveBullets.length; ++i)
    {
        Bullet* b = *(Bullet**)GetListItem(&bm->ActiveBullets, i);
        Entity* bulletEntity = b->Entity;
        DrawEntity(bulletEntity);
        // DrawEntityHitbox(bulletEntity);
    }
}

void DestroyBulletManager(BulletManager* bm)
{
    for(int i = 0; i < bm->TotalBullets - bm->ActiveBullets.length; ++i)
    {
        DestroyBullet(bm->Bullets[i]);
    }

    DestroyList(&bm->ActiveBullets);
}