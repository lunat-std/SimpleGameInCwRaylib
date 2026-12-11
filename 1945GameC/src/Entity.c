#include "Entity.h"
#include "stdlib.h"
#define SPRITE_SIZE 32
#define SCREENWIDTH 640
#define SCREENHEIGHT 480

void DestroyPool(Pool* p) {
    free(p->items);
    p->items = NULL;
    p->freeCount = 0;
    p->activeCount = 0;
    p->freeList = 0;
}

void SetUpAnimation(Animation* Animation ,float startX, float startY, float rectWidth, float rectheigh, float atlasWidth, float atlasHeight, int framecount, float duration ){
    Animation->rect.x = startX;
    Animation->rect.y = startY;
    Animation->rect.width = rectWidth;
    Animation->rect.height = rectheigh;
    Animation->width = atlasWidth;
    Animation->height = atlasHeight;
    Animation->duration = duration;
    Animation->frameCount = framecount;
    Animation->currentFrame = 0;
}

// void UpdateAnimation(Animation *a, unsigned int frameCounter){

//     if (a->frameCount <= 1 || a->duration <= 0.0f) return;  

//     int framesPerStep = (int)(a->duration * 60.0f);   
//     if (framesPerStep < 1) framesPerStep = 1;

//     if (frameCounter % framesPerStep != 0) return;   

//     float startX = a->rect.x - a->currentFrame * a->rect.width;
//     a->currentFrame = (a->currentFrame + 1) % a->frameCount;
//     a->rect.x = startX + a->currentFrame * a->rect.width;
// }
void UpdateAnimation(Animation *a, unsigned int frameCounter,int direction)
{
    if (a->frameCount <= 1 || a->duration <= 0.0f) return;   // niente da animare

    int framesPerStep = (int)(a->duration * 60.0f);          // secondi -> frame a 60 FPS
    if (framesPerStep < 1) framesPerStep = 1;

    if (frameCounter % framesPerStep != 0) return;           // non è ancora il momento

    bool horizontal = (direction == 1);

    // distanza tra l'inizio di un frame e l'inizio del successivo
    float step = (horizontal ? a->rect.width : a->rect.height) + 1;

    // asse su cui scorre l'animazione
    float *axis = horizontal ? &a->rect.x : &a->rect.y;

    float start = *axis - a->currentFrame * step;            // posizione del primo frame
    a->currentFrame = (a->currentFrame + 1) % a->frameCount;
    *axis = start + a->currentFrame * step;
}

void character_init(Entity* chr, Animation* anim){
    chr->pos.x =  SCREENWIDTH * 0.5f;
    chr->pos.y = -10;
    chr->texture = anim;
    chr->isActive = false;
    chr->direction = 1;
    Rectangle newCollider = {chr->pos.x,chr->pos.y,SPRITE_SIZE,SPRITE_SIZE}; 
    chr->collider = newCollider;
}
void InitPool(Pool *pool,Animation* anim){
    pool->items    = malloc(10 * sizeof(Entity));
    pool->freeList = malloc(10 * sizeof(int));
    for(int i = 0; i<10; i++){
        character_init(&pool->items[i], anim);
        pool->freeList[i] = 10 - 1 - i;
    }
    pool->freeCount = 10;
    pool->activeCount = 0;
}

Entity* SpawnFromPool(Pool* p, float x, float y){
    if(p->freeCount == 0) return NULL;
    int id = p->freeList[--p->freeCount];
    Entity* enemy = &p->items[id];
    enemy->pos.x = x;
    enemy->pos.y = y;
    enemy->isActive = true;
    p->activeCount++;
    return enemy;
}

void ReturnToPool(Pool* p,Entity* chr){
    if(!chr->isActive) return;

    chr->isActive = false;
    chr->pos.y = -10;
    chr->collider.y = -10; 
    int id = (int)(chr - p->items);
    p->freeList[p->freeCount++] = id;
    p->activeCount--;
}

void PoolUpdate(Pool* p,float speed)
{
    for(int i = 0;i<10;i++){
        Entity *e = &p->items[i];
        if(!e->isActive) continue;

        e->pos.y += (speed * e->direction); 
        e->collider.x = e->pos.x;
        e->collider.y = e->pos.y;
        if(e->pos.y >= SCREENHEIGHT + 30 || e->pos.y<-30) 
            ReturnToPool(p,e);
    }
}