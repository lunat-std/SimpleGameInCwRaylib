#ifndef ENTITY
#define ENTITY

#include "raylib.h"

typedef struct Animation
{
    Rectangle rect;
    
    unsigned int width;
    unsigned int height;
    float duration;
    unsigned int frameCount;
    unsigned int currentFrame;
}Animation;

typedef struct Entity
{
    Vector2 pos;
    Animation* texture;
    Rectangle collider;
    bool isActive;
    int direction;
}Entity;

typedef struct pool{
    Entity *items;
    //void* items;
    //size_t itemSize;
    int *freeList;
    int freeCount;
    int activeCount; 
}Pool;

void SetUpAnimation(Animation* Animation ,float startX, float startY, float rectWidth, float rectheigh, float atlasWidth, float atlasHeight, int framecount, float duration );
void character_init(Entity* chr, Animation* anim);
void InitPool(Pool *pool,Animation* anim);
void DestroyPool(Pool* p);
Entity* SpawnFromPool(Pool* p, float x, float y);
void ReturnToPool(Pool* p,Entity* chr);
void PoolUpdate(Pool* p, float speed);
void UpdateAnimation(Animation *a, unsigned int frameCounter,int direction);
#endif