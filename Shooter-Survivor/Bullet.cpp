#include "Bullet.h"
#include <cmath>
#include <vector>
#include <algorithm>
using namespace std;

static int worldW = 1920, worldH = 1080;
void setBulletWorld(int w, int h) { worldW = w; worldH = h; }

void spawnBullet(vector<Bullet>& bullets, float x, float y, float angle,
    int damage, int pierce, int bounces) {
    const float speed = 600.0f;
    bullets.push_back({ x, y, cos(angle) * speed, sin(angle) * speed,
                        1.5f, 4.0f, damage, true, pierce, bounces, -1 });
}

void updateBullets(vector<Bullet>& bullets, float dt) {
    for (Bullet& b : bullets) {
        b.x += b.sx * dt;
        b.y += b.sy * dt;
        b.life -= dt;
        if (b.life <= 0) b.alive = false;

        bool outX = b.x < 0 || b.x > worldW;
        bool outY = b.y < 0 || b.y > worldH;
        if (outX || outY) {
            if (b.bounces > 0) {                 // ricochet
                if (outX) { b.sx = -b.sx; b.x = (b.x < 0) ? 0.0f : (float)worldW; }
                if (outY) { b.sy = -b.sy; b.y = (b.y < 0) ? 0.0f : (float)worldH; }
                b.bounces--;
            }
            else {
                b.alive = false;                 // left the world
            }
        }
    }
    bullets.erase(remove_if(bullets.begin(), bullets.end(),
        [](const Bullet& b) { return !b.alive; }), bullets.end());
}

// Returns true if this hit should deal damage.
bool bulletHit(Bullet& b, int enemyId) {
    if (enemyId == b.lastHitId) return false;   // same enemy, still overlapping
    b.lastHitId = enemyId;
    if (b.pierceLeft > 0) b.pierceLeft--;       // passes through
    else b.alive = false;                       // normal bullet disappears
    return true;
}