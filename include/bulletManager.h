#ifndef BULLT_MNGR
#define BULLT_MNGR

#include "bullet.h"

typedef struct BulletManager
{
    Bullet** bullets;
    int availableBulletCount;
    int totalBullets;
} BulletManager;


BulletManager* InitBulletManager();
Bullet* PopBullet(BulletManager* bulletManager);
void PushBullet(BulletManager* bulletManager, Bullet* b);

#endif // BULLT_MNGR