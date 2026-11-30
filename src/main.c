#include "raylib.h"
#include "entity.h"
#include "bullet.h"
#include "player.h"

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    Player* player = InitPlayer(100, (Vector2){screenWidth * 0.5f, screenHeight * 0.5f}, (Vector2){61, 44});
    Bullet* testBullet = InitBullet(200, (Vector2){0, -1}, (Vector2){10, 10});

    InitWindow(screenWidth, screenHeight, "Window c:");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    AssignTexture(player->entity, "./assets/1945_atlas.png");

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {       
        // Input
        HandlePlayerInput(player);

        if(player->IsShooting)
        {
            PlayerShoot(player, testBullet);
        }

        // Update
        UpdatePlayer(player);
        UpdateBullet(testBullet);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawEntityHitbox(player->entity);
            DrawPlayer(player);
            DrawBullet(testBullet);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    DestroyPlayer(player);
    DestroyBullet(testBullet);

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}