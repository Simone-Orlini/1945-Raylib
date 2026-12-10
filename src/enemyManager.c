#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "enemyManager.h"
#include "bullet.h"

void InitEnemyManager(EnemyManager* em, int enemyCount)
{
    InitPooler(&em->EnemyPool, enemyCount, sizeof(Enemy));
    em->TotalEnemies = enemyCount;

    for(int i = 0; i < enemyCount; ++i)
    {
        Enemy e;
        InitEnemy(&e, 100, 1, (Vector2){32, 32});
        PushPoolElement(&em->EnemyPool, &e);
    }

    NewList(&em->ActiveEnemies, sizeof(Enemy));
    InitBulletManager(&em->BulletPool, enemyCount * 10);
}

Enemy* EnemyManagerActivateEnemy(EnemyManager* em)
{
    Enemy* enemy = (Enemy*)PopPoolElement(&em->EnemyPool);
    
    if(enemy == NULL) return NULL;

    AddListItem(&em->ActiveEnemies, enemy);
    printf("Added new enemy, new list length: %zu\n", em->ActiveEnemies.length);
    return (Enemy*)GetListItem(&em->ActiveEnemies, em->ActiveEnemies.length - 1);
}

void EnemyManagerDeactivateEnemy(EnemyManager* em, int index)
{
    Enemy* e = (Enemy*)GetListItem(&em->ActiveEnemies, index);
    if(e == NULL) return;
    EnemyRandomizePosition(e);
    PushPoolElement(&em->EnemyPool, e);
    RemoveListItem(&em->ActiveEnemies, index);
    printf("Removed enemy, new list length: %zu\n", em->ActiveEnemies.length);
}

void EnemyManagerUpdate(EnemyManager* em)
{
    // Update enemies
    int spawnChance = rand() % 100;

    if(spawnChance < 1){
        EnemyManagerActivateEnemy(em);
    }

    int enemiesToUpdate = em->ActiveEnemies.length;
    for(int i = 0; i < enemiesToUpdate; ++i)
    {
        Enemy* e = (Enemy*)GetListItem(&em->ActiveEnemies, i);
        if(e->IsShooting)
        {
            Bullet* b = BulletManagerActivateBullet(&em->BulletPool);
            EnemyShoot(e, b);
        }
        UpdateEnemy(e);

        if(e->entity->position.y > GetScreenHeight() + e->entity->dimensions.y)
        {
            EnemyManagerDeactivateEnemy(em, i);
        }
    }

    // Bullets
    BulletManagerUpdate(&em->BulletPool);
}

void EnemyManagerDraw(EnemyManager* em)
{
    for(int i = 0; i < em->ActiveEnemies.length; ++i)
    {
        DrawEnemy(GetListItem(&em->ActiveEnemies, i));
    }
}

void DestroyEnemyManager(EnemyManager* em)
{
    for(int i = 0; i < em->EnemyPool.TotalElements; ++i)
    {
        DestroyEnemy((Enemy*)PopPoolElement(&em->EnemyPool));
    }

    DestroyPool(&em->EnemyPool);
    DestroyList(&em->ActiveEnemies);
}