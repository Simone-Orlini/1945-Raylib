#ifndef ENEMY_MNGR_H
#define ENEMY_MNGR_H

#include "enemy.h"
#include "list.h"
#include "bulletManager.h"
#include "pooler.h"

typedef struct EnemyManager
{
    Pooler EnemyPool;
    List ActiveEnemies;
    int TotalEnemies;
    BulletManager BulletPool;
} EnemyManager;

void InitEnemyManager(EnemyManager* em, int enemyCount);
void EnemyManagerCheckBulletCollisions(EnemyManager* em, List* playerBullets);
void EnemyManagerUpdate(EnemyManager* em);
void EnemyManagerDraw(EnemyManager* em);

#endif // ENEMY_MNGR_H