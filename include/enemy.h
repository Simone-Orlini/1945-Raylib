#ifndef ENEMY_H
#define ENEMY_H

#include "entity.h"
#include "bullet.h"

typedef struct Enemy
{
    Entity* entity;
    float fireRate;
    float __timeToShoot;
    bool IsShooting;
} Enemy;

void InitEnemy(Enemy* e, int moveSpeed, int fireRate, Vector2 dimensions);
void EnemyShoot(Enemy* e, Bullet* b);
void EnemyRandomizePosition(Enemy* e);
void UpdateEnemy(Enemy* e);
void DrawEnemy(Enemy* e);
void DestroyEnemy(Enemy* e);

#endif // ENEMY_H