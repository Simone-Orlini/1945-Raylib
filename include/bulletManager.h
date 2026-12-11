#ifndef BULLT_MNGR
#define BULLT_MNGR

#include "bullet.h"
#include "list.h"
#include "pooler.h"

typedef struct 
{
    //Bullet** Bullets;
    Pooler Pool;
    List ActiveBullets;
    //int AvailableBulletCount;
    //int TotalBullets;
} BulletManager;


void InitBulletManager(BulletManager* bm, int bulletCount, Vector2 bulletDirection, float bulletSpeed);
// Bullet* PopBullet(BulletManager* bulletManager);
// bool PushBullet(BulletManager* bulletManager, Bullet* b);
Bullet* BulletManagerActivateBullet(BulletManager* bulletManager);
void BulletManagerDeactivateBullet(BulletManager* bulletManager, int index);
void BulletManagerUpdate(BulletManager* bulletManager);
void BulletManagerDraw(BulletManager* bulletManager);
void DestroyBulletManager(BulletManager* bulletManager);

#endif // BULLT_MNGR