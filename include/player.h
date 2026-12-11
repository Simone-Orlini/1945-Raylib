#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

/// @brief Struct that defines the player
typedef struct
{
    Entity entity;
    float FireRate;
    float __timeToShoot;
    bool IsShooting;
    Sound shootSound;
    int health;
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