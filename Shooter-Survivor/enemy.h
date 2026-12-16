#ifndef ENEMY_H
#define ENEMY_H

#include "texture.h"

enum EnemyType
{
    CHASER,
    FAST_DASHER,
    TANK
};

struct Enemy
{
    float x, y;

    float speed;
    float health;
    float maxHealth;
    float radius;
    float damage;

    EnemyType type;

    bool alive;

    float dashTimer;
    float dashCooldown;

    float dashDirectionX;
    float dashDirectionY;
    float shootTimer;

    unsigned int texture;
};

void initEnemyTextures();
void spawnRandomEnemy();
void spawnEnemy(float x, float y, EnemyType type);

void updateEnemies(float playerX, float playerY, float dt);

void drawEnemies();

float updateEnemyBullets(float playerX, float playerY, float dt);
void damageEnemy(int index, float damage);

void clearEnemies();

int getEnemyCount();

#endif
