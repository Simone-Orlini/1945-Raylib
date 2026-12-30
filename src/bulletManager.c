#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "bullet.h"
#include "bulletManager.h"
#include "list.h"
#include "pooler.h"

void InitBulletManager(BulletManager* bm, int bulletCount, Vector2 bulletDirection, float bulletSpeed)
{
    InitPooler(&bm->Pool, bulletCount, sizeof(Bullet));
    
    for(int i = 0; i < bulletCount; ++i)
    {
        Bullet b;
        InitBullet(&b, bulletSpeed, bulletDirection, (Vector2){11, 22});

        if(bulletDirection.y > 0)
        {
            EntityFlipTexture(&b.Entity, false, true);
        }

        PushPoolElement(&bm->Pool, &b);
    }

    NewList(&bm->ActiveBullets, sizeof(Bullet));
}

Bullet* BulletManagerActivateBullet(BulletManager* bm)
{
    Bullet* b = (Bullet*)PopPoolElement(&bm->Pool);
    
    if(b == NULL) return NULL;

    AddListItem(&bm->ActiveBullets, b);
    // printf("Added new bullet, new list length: %zu\n", bm->ActiveBullets.length);
    return (Bullet*)GetListItem(&bm->ActiveBullets, bm->ActiveBullets.length - 1);
}

void BulletManagerDeactivateBullet(BulletManager* bm, int index)
{
    Bullet* b = (Bullet*)GetListItem(&bm->ActiveBullets, index);
    if(b == NULL) return;
    b->IsShot = false;
    PushPoolElement(&bm->Pool, b);
    RemoveListItem(&bm->ActiveBullets, index);
    // printf("Removed bullet, new list length: %zu\n", bm->ActiveBullets.length);
}

void BulletManagerUpdate(BulletManager* bm)
{
    int bulletsToUpdate = bm->ActiveBullets.length;
    for(int i = bulletsToUpdate; i >= 0; --i)
    {
        Bullet* b = (Bullet*)GetListItem(&bm->ActiveBullets, i);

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
        Bullet* b = (Bullet*)GetListItem(&bm->ActiveBullets, i);
        Entity* bulletEntity = &(b->Entity);
        DrawEntity(bulletEntity);
    }
}

void DestroyBulletManager(BulletManager* bm)
{
    printf("Total elements: %d\n", bm->Pool.TotalElements);
    printf("Available bullets: %d\n", bm->Pool.AvailableElements);
    printf("Active bullets: %zu\n", bm->ActiveBullets.length);
    
    Bullet* bullet;
    while((bullet = (Bullet*)PopPoolElement(&bm->Pool)) != NULL)
    {
        if(bullet != NULL)
        {
            DestroyBullet(bullet);
        }
    }

    for(int i = 0; i < bm->ActiveBullets.length; ++i)
    {
        Bullet* b = (Bullet*)GetListItem(&bm->ActiveBullets, i);

        if(b != NULL)
        {
            DestroyBullet(b);
        }
    }

    DestroyPool(&bm->Pool);
    DestroyList(&bm->ActiveBullets);
}