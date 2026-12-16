#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <vector>

#include "enemy.h"
#include "texture.h"

using namespace std;

// ---- Round scaling (round 1 = base stats) ----
static const float HEALTH_PER_ROUND = 0.15f;   // +15% of base health each round
static const float DAMAGE_PER_ROUND = 0.10f;   // +10% of base damage each round

static const int TANK_SHOT_DAMAGE = 10;

// ---- Base stats per type, same order as EnemyType ----
struct EnemyStats { float radius, speed; int health, damage; };
static const EnemyStats STATS[ENEMY_TYPE_COUNT] = {
    //  radius  speed  health  damage
    {   32,     80,    40,     10 },   // CHASER
    {   30,     100,   20,     15 },   // FAST_DASHER
    {   52,     70,    120,    25 },   // TANK
};

// Where the creature sits inside its 250x220 image, so the sprite lines up with the hitbox.
// Measured in image pixels from the top-left corner.
struct SpriteInfo { float centerX, centerY, bodyHeight; };
static const SpriteInfo SPRITES[ENEMY_TYPE_COUNT] = {
    { 119, 110, 136 },
    { 131, 107, 154 },
    { 137, 110, 207 },
};
static const float IMAGE_W = 250.0f, IMAGE_H = 220.0f;

static unsigned int enemyTextures[ENEMY_TYPE_COUNT] = { 0, 0, 0 };

void initEnemyTextures()
{
    enemyTextures[CHASER]      = loadTexture("Images/E1.png");
    enemyTextures[FAST_DASHER] = loadTexture("Images/E2.png");
    enemyTextures[TANK]        = loadTexture("Images/E3.png");
}

EnemyType randomEnemyType()
{
    return (EnemyType)(rand() % ENEMY_TYPE_COUNT);
}

static int scaled(int base, float perRound, int round)
{
    return (int)lroundf(base * (1.0f + perRound * (round - 1)));
}

Enemy makeEnemy(Vec2 pos, EnemyType type, int round, int id)
{
    const EnemyStats& s = STATS[type];

    Enemy e = {};
    e.pos = pos;
    e.type = type;
    e.id = id;
    e.radius = s.radius;
    e.speed = s.speed;
    e.hp = e.maxHp = scaled(s.health, HEALTH_PER_ROUND, round);
    e.damage = scaled(s.damage, DAMAGE_PER_ROUND, round);
    e.shotDamage = scaled(TANK_SHOT_DAMAGE, DAMAGE_PER_ROUND, round);
    e.dashCooldown = 2.0f;
    return e;
}

void updateEnemies(vector<Enemy>& enemies, vector<EnemyProjectile>& projectiles,
                   Vec2 target, float dt)
{
    // move existing projectiles first, so new ones start at the tank
    for (EnemyProjectile& p : projectiles) {
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.life -= dt;
    }

    for (Enemy& e : enemies) {
        float dx = target.x - e.pos.x;
        float dy = target.y - e.pos.y;
        float distance = hypotf(dx, dy);
        if (distance < 0.001f) continue;

        Vec2 dir = { dx / distance, dy / distance };

        if (e.type == TANK) {
            e.shootTimer += dt;
            if (e.shootTimer >= SHOOT_COOLDOWN) {
                projectiles.push_back({ e.pos,
                    { dir.x * PROJECTILE_SPEED, dir.y * PROJECTILE_SPEED },
                    PROJECTILE_RADIUS, e.shotDamage, PROJECTILE_LIFE, true });
                e.shootTimer = 0;
            }
        }

        float movementSpeed = e.speed;

        if (e.type == FAST_DASHER) {
            e.dashCooldown -= dt;
            if (e.dashTimer <= 0 && e.dashCooldown <= 0) {
                e.dashDir = dir;
                e.dashTimer = 0.3f;
                e.dashCooldown = 2.0f;
            }
            if (e.dashTimer > 0) {
                e.dashTimer -= dt;
                movementSpeed = e.speed * 3;
                dir = e.dashDir;          // a dash keeps its starting direction
            }
        }

        float stopDistance = e.radius + 15;
        if (distance > stopDistance) {
            float movement = movementSpeed * dt;
            if (movement > distance - stopDistance)
                movement = distance - stopDistance;
            e.pos.x += dir.x * movement;
            e.pos.y += dir.y * movement;
        }
    }
}

static void fillCircle(Vec2 c, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(c.x, c.y);
    for (int i = 0; i <= 20; i++) {
        float a = i * 6.2831853f / 20;
        glVertex2f(c.x + cosf(a) * r, c.y + sinf(a) * r);
    }
    glEnd();
}

void drawEnemies(const vector<Enemy>& enemies)
{
    for (const Enemy& e : enemies) {
        if (enemyTextures[e.type] == 0) {      // image failed to load
            glColor3f(0.6f, 0.3f, 0.8f);
            fillCircle(e.pos, e.radius);
            continue;
        }

        const SpriteInfo& s = SPRITES[e.type];
        float scale = e.radius * 2.4f / s.bodyHeight;

        drawTexture(enemyTextures[e.type],
                    e.pos.x - s.centerX * scale,
                    e.pos.y - (IMAGE_H - s.centerY) * scale,   // y is flipped
                    IMAGE_W * scale,
                    IMAGE_H * scale);
    }
}

void drawEnemyProjectiles(const vector<EnemyProjectile>& projectiles)
{
    glColor3f(1.0f, 0.2f, 0.2f);
    for (const EnemyProjectile& p : projectiles)
        fillCircle(p.pos, p.radius);
}
