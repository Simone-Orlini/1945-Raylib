#ifndef BULLT_MNGR
#define BULLT_MNGR

#include "bullet.h"

typedef struct BulletManager
{
    Bullet** bullets;
    int availableBulletCount;
    int totalBullets;
} BulletManager;


BulletManager* InitBulletManager(int bulletCount);
Bullet* PopBullet(BulletManager* bulletManager);
bool PushBullet(BulletManager* bulletManager, Bullet* b);
void DestroyBulletManager(BulletManager* bm);

#endif // BULLT_MNGR