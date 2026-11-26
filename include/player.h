#ifndef PLAYER_H
#define PLAYER_H

typedef struct Entity Entity;

typedef struct Player
{
    Entity* entity;
} Player;

/**
 * Creates a new Player
 * @param moveSpeed Movement speed of the player
 * @param startPosition The starting position of the player
 * @param dimensions The dimensions of the player
 */
Player* InitPlayer(float moveSpeed, Vector2 startPosition, Vector2 dimensions);

/**
 * Handles the player input through the handleInput methonds
 * @param p Affected player
 */
void HandlePlayerInput(Player* p);

void UpdatePlayer(Player* p);

void DrawPlayer(Player* p);

/**
 * Destroys the player that is passed as a parameter
 * @param p Pointer to the player to destroy
 */
void DestroyPlayer(Player* p);

#endif // PLAYER_H