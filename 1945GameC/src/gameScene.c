#include "gamescene.h"
#include <raymath.h>

#define PLAYER_SHOOT_COOLDOWN 30
#define MAX_LIVES 3
#define MAX_HEALTH 125

int Score = 0;
float Health = 125;
int Lives  = MAX_LIVES;
enum WindowsType currentWindow = Menu;

void CheckCollisions(Entity* player, Pool* enemies, Pool* playerBullets, Pool* enemyBullets){

    for(int i = 0;i<10;i++){
        Entity *b = &playerBullets->items[i];
        if(!b->isActive) continue;
        for(int j = 0;j<10;j++){
            Entity *e = &enemies->items[j];
            if(!e->isActive) continue;
            
            if(CheckCollisionRecs(e->collider,b->collider)){
                ReturnToPool(enemies,e);
                ReturnToPool(playerBullets,b);
                SetScore(Score + 25);
            }
            if(CheckCollisionRecs(e->collider,player->collider)){
                TakeDamage(25);
                ReturnToPool(enemies,e);
            }
        }
    }
    for(int j = 0;j<10;j++){
        Entity *b = &enemyBullets->items[j];
        if(CheckCollisionRecs(b->collider,player->collider)){
            ReturnToPool(enemyBullets,b);
            TakeDamage(25);
        }       
    }
    for(int j = 0;j<10;j++){
        Entity *b = &enemies->items[j];
        if(CheckCollisionRecs(b->collider,player->collider)){
            ReturnToPool(enemies,b);
            TakeDamage(25);
        }       
    }
}


void ReadInput(Entity* player,Pool* pool, int frameCount,Sound sound){
    static int nextShotFrame = 0;

    if (IsKeyDown(KEY_RIGHT)) player->pos.x += 2.0f;
    if (IsKeyDown(KEY_LEFT)) player->pos.x -= 2.0f;
    if (IsKeyDown(KEY_UP)) player->pos.y -= 2.0f;
    if (IsKeyDown(KEY_DOWN)) player->pos.y += 2.0f;
    player->collider.x = player->pos.x;
    player->collider.y = player->pos.y;
    
    if (IsKeyDown(KEY_SPACE) && frameCount >= nextShotFrame){
        nextShotFrame = frameCount + PLAYER_SHOOT_COOLDOWN;
        Shoot(-1,player->pos,pool,sound);
    } 
}


void TakeDamage(float amount){
    SetHealth(Health - amount);
    if(Health <= 0){
        SetLives(Lives - 1);
        if(Lives == 0){
            SetWindowMode(GameOver);
        }
        else{
            SetHealth(MAX_HEALTH);
        }
    }
}

void Shoot(int dir,Vector2 pos,Pool* p,Sound sound)
{
    Vector2 offset = {10,50 * dir};
    Vector2 newPos = Vector2Add(pos,offset);
    Entity* b = SpawnFromPool(p,newPos.x,newPos.y);
    if(!b) return;   
    b->direction = dir;
    PlaySound(sound);
}

void SetHealth(float amount){
    Health = amount;
    // if(Health <= 0){
    //     SetWindowMode(GameOver);
    // }
}

void SetScore(int amount){
    Score = amount;
}

void SetWindowMode(enum WindowsType newWindows){
    currentWindow = newWindows;
}
void SetLives(int value) { 
    Lives = value; 
}