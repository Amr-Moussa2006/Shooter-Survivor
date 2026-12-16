#ifndef ENEMY_H
#define ENEMY_H

#include <vector>
using namespace std;

struct Vec2 { float x, y; };

enum EnemyType
{
    CHASER,
    FAST_DASHER,
    TANK,              // the one that shoots
    ENEMY_TYPE_COUNT
};

// The only Enemy struct in the game (collision, world and enemy code all use it)
struct Enemy
{
    Vec2 pos;
    EnemyType type;
    int id;                 // used so piercing bullets don't hit the same enemy twice

    float radius;           // hitbox
    float speed;
    int hp, maxHp;          // already scaled by round
    int damage;             // contact damage, scaled by round
    int shotDamage;         // projectile damage, scaled by round

    float dashTimer, dashCooldown;
    Vec2 dashDir;
    float shootTimer;
};

struct EnemyProjectile
{
    Vec2 pos, vel;
    float radius;           // hitbox
    int damage;
    float life;             // seconds left
    bool alive;
};

// Tank projectile
const float PROJECTILE_RADIUS = 10.0f;    // hitbox, also the drawn size
const float PROJECTILE_SPEED  = 300.0f;   // world units per second (player moves at 320)
const float PROJECTILE_LIFE   = 4.0f;
const float SHOOT_COOLDOWN    = 2.0f;

void initEnemyTextures();    // call once, after the window exists
EnemyType randomEnemyType();
Enemy makeEnemy(Vec2 pos, EnemyType type, int round, int id);

// Movement, dashing, shooting, and moving projectiles. Hits are handled in collision.cpp.
void updateEnemies(vector<Enemy>& enemies, vector<EnemyProjectile>& projectiles,
                   Vec2 target, float dt);

void drawEnemies(const vector<Enemy>& enemies);
void drawEnemyProjectiles(const vector<EnemyProjectile>& projectiles);

#endif
