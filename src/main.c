#include <stdio.h>
#include "raylib.h"
#include "entity.h"
#include "bullet.h"
#include "player.h"
#include "bulletManager.h"

int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 800;
    const int screenHeight = 450;

    BulletManager bulletManager;
    InitBulletManager(&bulletManager, 10);
    Player player;
    InitPlayer(&player, 100, (Vector2){screenWidth * 0.5f, screenHeight * 0.5f}, (Vector2){61, 44}, 0.3f);

    InitWindow(screenWidth, screenHeight, "Window c:");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    AssignTexture(player.entity, "./assets/1945_atlas.png");

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {       
        // Input
        HandlePlayerInput(&player);

        if(player.IsShooting)
        {
            Bullet* b = BulletManagerActivateBullet(&bulletManager);
            if(b != NULL)
            {
                printf("Player shoot!\n");
                PlayerShoot(&player, b);
            }
        }

        // Update
        UpdatePlayer(&player);
        BulletManagerUpdate(&bulletManager);

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            DrawEntityHitbox(player.entity);
            DrawPlayer(&player);
            BulletManagerDraw(&bulletManager);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    DestroyPlayer(&player);
    DestroyBulletManager(&bulletManager);

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}