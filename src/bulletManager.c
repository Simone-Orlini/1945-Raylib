#include <stdlib.h>
#include <stdbool.h>
#include "raylib.h"
#include "bulletManager.h"

BulletManager* InitBulletManager(int bulletCount)
{
    BulletManager* bm = malloc(sizeof(BulletManager));

    bm->availableBulletCount = bulletCount;
    bm->totalBullets = bulletCount;
    bm->bullets = malloc(sizeof(Bullet*) * bulletCount);

    for(int i = 0; i < bulletCount; ++i)
    {
        bm->bullets[i] = InitBullet(200, (Vector2){0, -1}, (Vector2){10, 10});
    }

    return bm;
}

Bullet* PopBullet(BulletManager* bulletManager)
{
    if(bulletManager->availableBulletCount <= 0) return false;

    int index = bulletManager->availableBulletCount - 1;
    
    Bullet* result = bulletManager->bullets[index];
    bulletManager->bullets[index] = NULL;
    --bulletManager->availableBulletCount;

    return result;
}

bool PushBullet(BulletManager* bulletManager, Bullet* b)
{
    if(bulletManager->availableBulletCount == bulletManager->totalBullets) return false;
    
    ++bulletManager->availableBulletCount;
    bulletManager->bullets[bulletManager->availableBulletCount - 1] = b;
    
    return true;
}

void DestroyBulletManager(BulletManager* bm)
{
    for(int i = 0; i < bm->totalBullets; ++i)
    {
        DestroyBullet(bm->bullets[i]);
    }

    free(bm);
}