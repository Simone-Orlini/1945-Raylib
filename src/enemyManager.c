#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "enemyManager.h"
#include "bullet.h"
#include "utilities.h"

void InitEnemyManager(EnemyManager* em, int enemyCount)
{
    InitPooler(&em->EnemyPool, enemyCount, sizeof(Enemy));
    em->TotalEnemies = enemyCount;

    for(int i = 0; i < enemyCount; ++i)
    {
        Enemy e = {0};
        InitEnemy(&e, 150, 1, (Vector2){32, 32});
        PushPoolElement(&em->EnemyPool, &e);
    }

    NewList(&em->ActiveEnemies, sizeof(Enemy));
    InitBulletManager(&em->BulletPool, enemyCount * 10, (Vector2){0, 1}, 200);
}

Enemy* EnemyManagerActivateEnemy(EnemyManager* em)
{
    Enemy* enemy = (Enemy*)PopPoolElement(&em->EnemyPool);
    
    if(enemy == NULL) return NULL;

    AddListItem(&em->ActiveEnemies, enemy);
    // printf("Added new enemy, new list length: %zu\n", em->ActiveEnemies.length);
    return (Enemy*)GetListItem(&em->ActiveEnemies, em->ActiveEnemies.length - 1);
}

void EnemyManagerDeactivateEnemy(EnemyManager* em, int index)
{
    Enemy* e = (Enemy*)GetListItem(&em->ActiveEnemies, index);
    if(e == NULL) return;
    EnemyRandomizePosition(e);
    PushPoolElement(&em->EnemyPool, e);
    RemoveListItem(&em->ActiveEnemies, index);
    // printf("Removed enemy, new list length: %zu\n", em->ActiveEnemies.length);
}

void EnemyManagerCheckBulletCollisions(EnemyManager* em, List* playerBullets)
{
    int activeEnemies = em->ActiveEnemies.length;
    int activeBullets = playerBullets->length;
    
    if(activeBullets <= 0 || activeEnemies <= 0) return;

    for(int i = activeEnemies - 1; i >= 0; --i)
    {
        Enemy* e = GetListItem(&em->ActiveEnemies, i);
        for(int j = 0; j < activeBullets; ++j)
        {
            Bullet* b = GetListItem(playerBullets, j);
            Collision collision = {0};
            bool result = CheckEntityCollision(&e->Entity, &b->Entity, &collision);

            if(result)
            {
                puts("Collision detected!");
                b->IsShot = false;
                EnemyManagerDeactivateEnemy(em, i);
                break;
            }
        }
    }
}

void EnemyManagerUpdate(EnemyManager* em)
{
    // Update enemies
    int spawnChance = rand() % 1000;

    if(spawnChance < 5){
        EnemyManagerActivateEnemy(em);
    }

    int enemiesToUpdate = em->ActiveEnemies.length;
    for(int i = enemiesToUpdate - 1; i >= 0; --i)
    {
        Enemy* e = (Enemy*)GetListItem(&em->ActiveEnemies, i);
        
        if(e == NULL) continue;

        if(e->IsShooting)
        {
            Bullet* b = BulletManagerActivateBullet(&em->BulletPool);
            // printf("Bullet id: %d\n", b->Entity.id);
            if(b != NULL)
            {
                EnemyShoot(e, b);
                // printf("Enemy %d shoot! Bullet position: {%f, %f}\n", e->Entity.id, b->Entity.position.x, b->Entity.position.y);
            }
        }

        UpdateEnemy(e);

        if(e->Entity.position.y > GetScreenHeight() + e->Entity.dimensions.y)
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

    BulletManagerDraw(&em->BulletPool);
}

void DestroyEnemyManager(EnemyManager* em)
{
    Enemy* enemy;
    while((enemy = (Enemy*)PopPoolElement(&em->EnemyPool)) != NULL)
    {
        if(enemy != NULL)
        {
            DestroyEnemy(enemy);
        }
    }

    for(int i = 0; i < em->ActiveEnemies.length; ++i)
    {
        Enemy* e = (Enemy*)GetListItem(&em->ActiveEnemies, i);

        if(e != NULL)
        {
            DestroyEnemy(e);
        }
    }

    DestroyPool(&em->EnemyPool);
    DestroyList(&em->ActiveEnemies);
}