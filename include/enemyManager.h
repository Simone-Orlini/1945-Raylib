#ifndef ENEMY_MNGR_H
#define ENEMY_MNGR_H

#include "list.h"
#include "bulletManager.h"
#include "manager.h"

typedef struct EnemyManager
{
    Manager manager;
    BulletManager BulletPool;
} EnemyManager;

void InitEnemyManager(EnemyManager* em, int enemyCount);
void EnemyManagerCheckBulletCollisions(EnemyManager* em, List* playerBullets);
void EnemyManagerUpdate(EnemyManager* em);
void EnemyManagerDraw(EnemyManager* em);
void DestroyEnemyManager(EnemyManager* em);

#endif // ENEMY_MNGR_H