#include "raylib.h"
#include "Entity.h"
#include "gamescene.h"

#define SPRITE_SIZE 32
#define SCREENWIDTH 640
#define SCREENHEIGHT 480


int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    //const int SCREENWIDTH = 640;
    //const int screenHeight = 480;

    InitWindow(SCREENWIDTH, SCREENHEIGHT, "1945");
    
    Animation background;
    SetUpAnimation(&background,8*SPRITE_SIZE + 12,11*SPRITE_SIZE + 15,SPRITE_SIZE,SPRITE_SIZE,SPRITE_SIZE*2,SPRITE_SIZE,2,0.5);

    //Animation enemyAnimation = { 4 ,15 * SPRITE_SIZE -13, SPRITE_SIZE,SPRITE_SIZE,1,SPRITE_SIZE,SPRITE_SIZE,3,1};
    Animation enemyAnimation;
    SetUpAnimation(&enemyAnimation,4 ,15 * SPRITE_SIZE -13, SPRITE_SIZE,SPRITE_SIZE,SPRITE_SIZE * 3,SPRITE_SIZE,3,0.5f);
    Animation fireAnimation;
    SetUpAnimation(&fireAnimation,4,SPRITE_SIZE*5 + 10,SPRITE_SIZE,SPRITE_SIZE,SPRITE_SIZE,SPRITE_SIZE,1,1);
    
    Texture2D atlas = LoadTexture("resources/1945_atlas.png");
    Pool enemies;
    InitPool(&enemies,&enemyAnimation);
    Pool playerBullets;
    Pool enemyBullets;
    InitPool(&playerBullets,&fireAnimation);
    InitPool(&enemyBullets,&fireAnimation);
    Sound shootSound = LoadSound("resources/laser.sound.mp3");
    SpawnFromPool(&enemies,SCREENWIDTH* 0.5f, 0);
    Entity player;
    //Animation playerAnimation = {9 * SPRITE_SIZE + 14 ,3 * SPRITE_SIZE + 8, SPRITE_SIZE*2,SPRITE_SIZE * 2, 1, SPRITE_SIZE*2,SPRITE_SIZE*2,3,1};
    Animation playerAnimation;
    SetUpAnimation(&playerAnimation,9 * SPRITE_SIZE + 14,3 * SPRITE_SIZE + 8,SPRITE_SIZE*2,SPRITE_SIZE * 2,SPRITE_SIZE*2,(SPRITE_SIZE*2) * 3,3,0.5f);
    Rectangle playerCollider = {player.pos.x,player.pos.y,SPRITE_SIZE * 2,SPRITE_SIZE * 2}; 
    player.collider = playerCollider;
    player.texture = &playerAnimation;
    player.pos.x = (float)SCREENWIDTH/2;
    player.pos.y = (float)SCREENHEIGHT/2;

    unsigned int frameCounter = 0;
    unsigned int spawnEnemyDeley = 60 * GetRandomValue(4,8);
    unsigned int shootEnemyDeley = GetRandomValue(1,4);
    SetHealth(125);
    SetScore(0);
    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    Rectangle playButton = { SCREENWIDTH/2 - 100, 170, 200, 50 };
    //--------------------------------------------------------------------------------------
    InitAudioDevice();
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        switch (currentWindow)
        {
        case Menu:
        {
            bool clicked = IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
                               CheckCollisionPointRec(GetMousePosition(), playButton);

                if (clicked || IsKeyPressed(KEY_ENTER)) {
                    // Reset dello stato di gioco
                    //DestroyPool(&enemies);
                    //DestroyPool(&playerBullets);
                    //DestroyPool(&enemyBullets);

                    player.pos.x = (float)SCREENWIDTH/2;
                    player.pos.y = (float)SCREENHEIGHT/2;
                    player.collider.x = player.pos.x;
                    player.collider.y = player.pos.y;

                    spawnEnemyDeley = 60 * GetRandomValue(3,8);
                    shootEnemyDeley = GetRandomValue(1,4);
                    SetHealth(125);

                    SpawnFromPool(&enemies, SCREENWIDTH * 0.5f, 0);
                    currentWindow = GameScene;
                }

                //draw
            BeginDrawing();
                ClearBackground(DARKBLUE);

                const char *title = "1945";
                DrawText(title, SCREENWIDTH/2 - MeasureText(title, 60)/2, 120, 60, WHITE);

                bool hover = CheckCollisionPointRec(GetMousePosition(), playButton);
                DrawRectangleLinesEx(playButton, 3, WHITE);
                DrawRectangleRec(playButton, hover ? LIGHTGRAY : GRAY);
                const char *label = "PLAY";
                DrawText(label,
                    (int)(playButton.x + playButton.width/2 - MeasureText(label, 30)/2),
                    (int)(playButton.y + playButton.height/2 - 15),
                    30, BLACK);
                    
                    DrawTextureRec(atlas,(Rectangle){3 * SPRITE_SIZE, 18 * SPRITE_SIZE, 9 * SPRITE_SIZE, 4 * SPRITE_SIZE},(Vector2){(SCREENWIDTH * 0.5f) - 150,SCREENHEIGHT * 0.5f}, WHITE);
            EndDrawing();
        } break;
        case GameScene:{
                // Update
        //----------------------------------------------------------------------------------
        frameCounter++;
        UpdateAnimation(&background,frameCounter,1);
        UpdateAnimation(&playerAnimation,frameCounter,-1);
        UpdateAnimation(&enemyAnimation,frameCounter,1);
        UpdateAnimation(&fireAnimation,frameCounter,1);


        ReadInput(&player,&playerBullets,frameCounter,shootSound);
        CheckCollisions(&player, &enemies, &playerBullets,&enemyBullets);
        
        PoolUpdate(&enemies,2);
        PoolUpdate(&enemyBullets,4);
        PoolUpdate(&playerBullets,4);
        if((frameCounter%spawnEnemyDeley) == 0){
            SpawnFromPool(&enemies,GetRandomValue(0,SCREENWIDTH),-10);
            spawnEnemyDeley = 60 * GetRandomValue(1,6);
        }

        if(frameCounter %  (shootEnemyDeley * 60) == 0){
            for(int i = 0;i<10;i++){
                Entity *e = &enemies.items[i];
                if(!e->isActive) continue;
                Shoot(1,e->pos,&enemyBullets,shootSound);
            }    
        }

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);
            for(int i = 0;i<SCREENWIDTH/SPRITE_SIZE; i++){
                for(int j = 0; j<SCREENHEIGHT/SPRITE_SIZE;j++){
                    DrawTextureRec(atlas,background.rect,(Vector2){i * SPRITE_SIZE,j * SPRITE_SIZE},WHITE);
                }
            }
            DrawTextureRec(atlas,playerAnimation.rect,player.pos,WHITE );
            //DrawRectangle(player.collider.x,player.collider.y,player.collider.width,player.collider.height,RED); //DEBUG:collider

            for(int i = 0;i<10;i++){
                Entity *e = &enemies.items[i];
                if(!e->isActive) continue;
                //DrawRectangle(e->collider.x,e->collider.y,e->collider.width,e->collider.height,RED); //DEBUG:collider
                DrawTextureRec(atlas,e->texture->rect,e->pos,WHITE );
            }
            for(int i = 0;i<10;i++){
                Entity *b = &enemyBullets.items[i];
                if(!b->isActive) continue;
                //DrawRectangle(b->collider.x,b->collider.y,b->collider.width,b->collider.height,RED);    //DEBUG:collider
                DrawTextureRec(atlas,b->texture->rect,b->pos,WHITE );
            }
            for(int i = 0;i<10;i++){
                Entity *b = &playerBullets.items[i];
                if(!b->isActive) continue;
                //DrawRectangle(b->collider.x,b->collider.y,b->collider.width,b->collider.height,RED);    //DEBUG:collider
                DrawTextureRec(atlas,b->texture->rect,b->pos,WHITE );
            }
           // UI
            DrawRectangle(0,SCREENHEIGHT - 125,SCREENWIDTH,125,GRAY);
            Rectangle uiRect = {3 * SPRITE_SIZE, 18 * SPRITE_SIZE, 9 * SPRITE_SIZE, 4 * SPRITE_SIZE};
            DrawTextureRec(atlas,uiRect,(Vector2){SCREENWIDTH - 300,SCREENHEIGHT - 125}, WHITE);
            DrawRectangle(25,SCREENHEIGHT - 75,125,20,BLACK);   //empty healthbar
            DrawRectangle(25,SCREENHEIGHT - 75,Health,20,GREEN);   //full healthbar
            DrawText(TextFormat("SCORE: %d", Score) ,25,SCREENHEIGHT - 40,20,WHITE);
            for(int i = 0; i<Lives;i++){
                DrawTextureRec(atlas,(Rectangle){6 * SPRITE_SIZE + 10,9 * SPRITE_SIZE - 19,SPRITE_SIZE ,SPRITE_SIZE},(Vector2){(40 * (i +1)),SCREENHEIGHT - 110},WHITE );
            }

        EndDrawing();
    

        }break;
        case GameOver:{

            BeginDrawing();
            ClearBackground(DARKBLUE);
            DrawText(TextFormat("GameOver"),(SCREENWIDTH * 0.5f) - 100 , SCREENHEIGHT * 0.5f, 50,RED);
            EndDrawing();

        }break;
        default:
            break;
        }
    }
       // ----------------------------------------------------------------------------------
    // De-Initialization
    //--------------------------------------------------------------------------------------
    DestroyPool(&enemies);
    DestroyPool(&playerBullets);
    DestroyPool(&enemyBullets);
    UnloadSound(shootSound);
    CloseAudioDevice();
    CloseWindow();        // Close window and OpenGL context
    return 0;
}