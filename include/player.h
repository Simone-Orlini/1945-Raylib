#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"
#include "raylib.h"
#include "list.h"
#include "enemy.h"

/// @brief Struct that defines the player
typedef struct
{
    Entity Entity;
    float FireRate;
    float __timeToShoot;
    float __invincibilityTimer;
    float Invincibility;
    bool IsInvincible;
    bool IsShooting;
    Sound ShootSound;
    int Health;
} Player;

/// @brief Creates a new Player
/// @param p Player to initialize
/// @param moveSpeed Movement speed of the player
/// @param startPosition The starting position of the player
/// @param dimensions The dimensions of the player
/// @param fireRate Rate of fire of the player
void InitPlayer(Player* p, float moveSpeed, Vector2 startPosition, Vector2 dimensions, float fireRate);

/// @brief Handles the player input through the handleInput methonds
/// @param p Affected player
void HandlePlayerInput(Player* p);

/// @brief 
/// @param p 
/// @param b 
void PlayerShoot(Player* p, Bullet* b);

/// @brief 
/// @param p 
/// @param enemies 
void PlayerCheckEnemyCollision(Player* p, List* enemies);

/// @brief 
/// @param p 
/// @param enemyBullets 
void PlayerCheckBulletCollision(Player* p, List* enemyBullets);

/// @brief Updates the player
/// @param p Player to update
void UpdatePlayer(Player* p);

/// @brief Draws the player on the screen
/// @param p Player to draw
void DrawPlayer(Player* p);

/// @brief Destroys the player that is passed as a parameter
/// @param p Pointer to the player to destroy
void DestroyPlayer(Player* p);

#endif // PLAYER_H