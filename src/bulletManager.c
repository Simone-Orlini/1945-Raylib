#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "bullet.h"
#include "bulletManager.h"
#include "list.h"
#include "pooler.h"

void InitBulletManager(BulletManager* bm, int bulletCount)
{
    InitPooler(&bm->Pool, bulletCount, sizeof(Bullet*));
    
    for(int i = 0; i < bulletCount; ++i)
    {
        Bullet* b = InitBullet(200, (Vector2){0, -1}, (Vector2){11, 22});
        PushPoolElement(&bm->Pool, &b);
    }

    NewList(&bm->ActiveBullets, sizeof(Bullet*));
}

Bullet* BulletManagerActivateBullet(BulletManager* bm)
{
    Bullet* bullet = *(Bullet**)PopPoolElement(&bm->Pool);
    
    if(bullet == NULL) return NULL;

    AddListItem(&bm->ActiveBullets, &bullet);
    // printf("Added new bullet, new list length: %zu\n", bm->ActiveBullets.length);
    return bullet;
}

void BulletManagerDeactivateBullet(BulletManager* bm, int index)
{
    Bullet* b = *(Bullet**)GetListItem(&bm->ActiveBullets, index);
    if(b == NULL) return;
    PushPoolElement(&bm->Pool, &b);
    RemoveListItem(&bm->ActiveBullets, index);
}

void BulletManagerUpdate(BulletManager* bm)
{
    int bulletsToUpdate = bm->ActiveBullets.length;
    for(int i = 0; i < bulletsToUpdate; ++i)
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
    }
}

void DestroyBulletManager(BulletManager* bm)
{
    printf("Total elements: %d\n", bm->Pool.TotalElements);
    printf("Available bullets: %d\n", bm->Pool.AvailableElements);
    printf("Active bullets: %zu\n", bm->ActiveBullets.length);
    
    Bullet** poolSlot;
    while((poolSlot = (Bullet**)PopPoolElement(&bm->Pool)) != NULL)
    {
        if(*poolSlot != NULL)
        {
            DestroyBullet(*poolSlot);
        }
    }

    for(int i = 0; i < bm->ActiveBullets.length; ++i)
    {
        Bullet* b = *(Bullet**)GetListItem(&bm->ActiveBullets, i);

        if(b != NULL)
        {
            DestroyBullet(b);
        }
    }

    DestroyPool(&bm->Pool);
    DestroyList(&bm->ActiveBullets);
}