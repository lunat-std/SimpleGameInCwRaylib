#ifndef GAMESCENE
#define GAMESCENE

#include "Entity.h"

enum WindowsType
{
    Menu,
    GameScene,
    GameOver
};


extern int Score;
extern float Health;
extern enum WindowsType currentWindow;
extern int Lives;  

void SetHealth(float amount);
void SetScore(int amount);
void SetLives(int value);
void SetWindowMode(enum WindowsType newWindows);
void CheckCollisions(Entity* player, Pool* enemies, Pool* playerBullets, Pool* enemyBullets);
void TakeDamage(float amounts);
void ReadInput(Entity* player,Pool* pool,int frameCount,Sound sound);
void Shoot(int dir,Vector2 pos,Pool* p,Sound sound);



#endif