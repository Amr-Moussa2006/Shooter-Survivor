
#include <windows.h>
#include <GL/glut.h>

#include "enemy.h"
#include "pickup.h"
#include <algorithm>
#include <vector>
#include <cmath>
#include <iostream>

using namespace std;

static vector<Enemy> enemies;
struct EnemyBullet { float x, y, vx, vy, damage; bool active; };
static vector<EnemyBullet> enemyBullets;
static unsigned int enemyTextures[3] = { 0, 0, 0 };

void initEnemyTextures()
{
    enemyTextures[CHASER] = loadTexture("images\\E1.png");
    enemyTextures[FAST_DASHER] = loadTexture("images\\E2.png");
    enemyTextures[TANK] = loadTexture("images\\E3.png");

    cout << "Chaser: " << enemyTextures[CHASER] << endl;
    cout << "Dasher: " << enemyTextures[FAST_DASHER] << endl;
    cout << "Tank: " << enemyTextures[TANK] << endl;
}
void spawnRandomEnemy()
{
    float x = 30 + rand() % 740;
    float y = 30 + rand() % 540;
    switch (rand() % 4)
    {
    case 0: x = 30;  break;  
    case 1: x = 770; break;  
    case 2: y = 30;  break;  
    default: y = 570; break; 
    }

    int type = rand() % 3;

    spawnEnemy(x, y, (EnemyType)type);
}
void spawnEnemy(float x, float y, EnemyType type)
{
    Enemy e = {};

    e.x = x;
    e.y = y;
    e.type = type;
    e.alive = true;

    if (type == CHASER)
    {
        e.speed = 80;
        e.health = 40;
        e.maxHealth = 40;
        e.radius = 22;
        e.damage = 10;
    }
    else if (type == FAST_DASHER)
    {
        e.speed = 100;
        e.health = 20;
        e.maxHealth = 20;
        e.radius = 19;
        e.damage = 15;
    }
    else
    {
        e.speed = 70;
        e.health = 120;
        e.maxHealth = 120;
        e.radius = 30;
        e.damage = 25;
    }

    e.dashTimer = 0;
    e.dashCooldown = 2;

    e.texture = enemyTextures[type];

    enemies.push_back(e);
}

void updateEnemies(float playerX, float playerY, float dt)
{
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        Enemy& e = enemies[i];

        if (!e.alive)
            continue;

        float dx = playerX - e.x;
        float dy = playerY - e.y;

        float distance = sqrt(dx * dx + dy * dy);

        if (distance < 0.001f)
            continue;

        float dirX = dx / distance;
        float dirY = dy / distance;
        if (e.type == TANK)
        {
            e.shootTimer += dt;

            if (e.shootTimer >= 2.0f)   
            {
                enemyBullets.push_back({ e.x, e.y, dirX * 250, dirY * 250, 10, true });
                e.shootTimer = 0;
            }
        }
        float movementSpeed = e.speed;

        if (e.type == FAST_DASHER)
        {
            e.dashCooldown -= dt;

            if (e.dashTimer > 0)
            {
                e.dashTimer -= dt;
                movementSpeed = e.speed * 3;
            }
            else if (e.dashCooldown <= 0)
            {
                e.dashDirectionX = dirX;
                e.dashDirectionY = dirY;

                e.dashTimer = 0.3f;
                e.dashCooldown = 2;

                movementSpeed = e.speed * 3;
            }
        }

        float stopDistance = e.radius + 15;
        float movement = movementSpeed * dt;

        if (distance > stopDistance)
        {
            if (movement > distance - stopDistance)
                movement = distance - stopDistance;

            if (e.type == FAST_DASHER && e.dashTimer > 0)
            {
                e.x += e.dashDirectionX * movement;
                e.y += e.dashDirectionY * movement;
            }
            else
            {
                e.x += dirX * movement;
                e.y += dirY * movement;
            }
        }
    }
}

void drawEnemies()
{
    for (int i = 0; i < (int)enemies.size(); i++)
    {
        Enemy& e = enemies[i];

        if (!e.alive)
            continue;

        if (e.texture != 0)
        {
            drawTexture(
                e.texture,
                e.x - e.radius,
                e.y - e.radius,
                e.radius * 2,
                e.radius * 2
            );
        }
    }
    glColor3f(1.0f, 0.0f, 0.0f);   

    for (const EnemyBullet& b : enemyBullets)
    {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(b.x, b.y);

        for (int j = 0; j <= 20; j++)
        {
            float angle = j * 6.2831853f / 20;
            glVertex2f(b.x + cos(angle) * 5, b.y + sin(angle) * 5);
        }

        glEnd();
    }

    /*glColor3f(1, 1, 1);*/
}
void damageEnemy(int index, float damage)
{
    if (index < 0 || index >= (int)enemies.size())
        return;

    Enemy& e = enemies[index];

    if (!e.alive)
        return;

    e.health -= damage;

    if (e.health <= 0)
    {
        e.alive = false;
        spawnRandomPickup(e.x, e.y);
    }
}

void clearEnemies()
{
    enemies.clear();
    enemyBullets.clear();
}

int getEnemyCount()
{
    return (int)enemies.size();
}
float updateEnemyBullets(float playerX, float playerY, float dt)
{
    float totalDamage = 0;

    for (EnemyBullet& b : enemyBullets)
    {
        b.x += b.vx * dt;
        b.y += b.vy * dt;

        float dx = playerX - b.x;
        float dy = playerY - b.y;

        if (dx * dx + dy * dy <= 20 * 20)   
        {
            totalDamage += b.damage;
            b.active = false;
        }
        else if (b.x < 0 || b.x > 800 || b.y < 0 || b.y > 600)
            b.active = false;
    }

    enemyBullets.erase(
        remove_if(enemyBullets.begin(), enemyBullets.end(),
            [](const EnemyBullet& b) { return !b.active; }),
        enemyBullets.end());

    return totalDamage;
}