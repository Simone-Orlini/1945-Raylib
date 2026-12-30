#include <stdlib.h>
#include "raylib.h"
#include "enemyManager.h"
#include "bullet.h"
#include "utilities.h"
#include "pooler.h"
#include "manager.h"
#include "enemy.h"

void InitEnemyManager(EnemyManager* em, int enemyCount)
{
    InitManager(&em->manager, enemyCount, sizeof(Enemy));

    for(int i = 0; i < enemyCount; ++i)
    {
        Enemy e = {0};
        InitEnemy(&e, 150, 1, (Vector2){32, 32});
        PushPoolElement(&em->manager.Items, &e);
    }

    InitBulletManager(&em->BulletPool, enemyCount * 10, (Vector2){0, 1}, 200);
}

Enemy* EnemyManagerActivateEnemy(EnemyManager* em)
{
    Enemy* e = (Enemy*)ManagerActivateItem(&em->manager);
    if(e == NULL) return NULL;
    return e;
}

void EnemyManagerDeactivateEnemy(EnemyManager* em, int index)
{
    Enemy* e = ManagerDeactivateItem(&em->manager, index);
    if(e == NULL) return;
    EnemyRandomizePosition(e);
}

void EnemyManagerCheckBulletCollisions(EnemyManager* em, List* playerBullets)
{
    int activeEnemies = em->manager.ActiveItems.length;
    int activeBullets = playerBullets->length;
    
    if(activeBullets <= 0 || activeEnemies <= 0) return;

    for(int i = activeEnemies - 1; i >= 0; --i)
    {
        Enemy* e = GetListItem(&em->manager.ActiveItems, i);
        for(int j = 0; j < activeBullets; ++j)
        {
            Bullet* b = GetListItem(playerBullets, j);
            Collision collision = {0};
            bool result = CheckEntityCollision(&e->Entity, &b->Entity, &collision);

            if(result)
            {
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

    UpdateManager(&em->manager, UpdateEnemy);

    int enemiesToUpdate = em->manager.ActiveItems.length;
    for(int i = enemiesToUpdate - 1; i >= 0; --i)
    {
        Enemy* e = (Enemy*)GetListItem(&em->manager.ActiveItems, i);
        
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
    DrawManager(&em->manager, DrawEnemy);
    BulletManagerDraw(&em->BulletPool);
}

void DestroyEnemyManager(EnemyManager* em)
{
    DestroyManager(&em->manager, DestroyEnemy);
    DestroyBulletManager(&em->BulletPool);
}