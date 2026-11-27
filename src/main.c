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

    Player* player = InitPlayer(100, (Vector2){screenWidth * 0.5f - 40, screenHeight * 0.5f - 40}, (Vector2){40, 60});
    Bullet* testBullet = InitBullet(200, (Vector2){0, -1}, (Vector2){10, 10});

    InitWindow(screenWidth, screenHeight, "Window c:");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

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