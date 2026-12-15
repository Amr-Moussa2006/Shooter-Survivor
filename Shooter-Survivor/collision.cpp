#include "collision.h"
#include "texture.h"   // for WIDTH and HEIGHT
#include <algorithm>
#include <cmath>
#include <cstdlib>
using namespace std;

bool overlap(Vec2 a, float ra, Vec2 b, float rb) {
    float dx = a.x - b.x, dy = a.y - b.y, r = ra + rb;
    return dx*dx + dy*dy <= r*r;
}

bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc) {
    float abx = b.x - a.x, aby = b.y - a.y;
    float len2 = abx*abx + aby*aby;
    float t = len2 > 0 ? ((c.x - a.x)*abx + (c.y - a.y)*aby) / len2 : 0;
    t = clamp(t, 0.0f, 1.0f);
    return overlap({ a.x + abx*t, a.y + aby*t }, ra, c, rc);
}

static void spawnDrops(Vec2 at, vector<Pickup>& pickups) {
    pickups.push_back({ at, Drop::XP });
    if (rand() % 100 < 50) pickups.push_back({ { at.x + 40, at.y }, Drop::Coin });
    if (rand() % 100 < 20) pickups.push_back({ { at.x - 40, at.y }, Drop::Health });
}

void updateCollisions(Player& p, vector<Enemy>& enemies, vector<Bullet>& bullets,
                      vector<Pickup>& pickups, float dt) {
    p.invuln -= dt;
    for (const Enemy& e : enemies)
        if (p.invuln <= 0 && overlap(p.pos, p.radius, e.pos, e.radius)) {
            p.hp -= 10;
            p.invuln = 1.0f;
        }

    for (Bullet& b : bullets) {
        Vec2 next = { b.pos.x + b.vel.x*dt, b.pos.y + b.vel.y*dt };
        for (Enemy& e : enemies)
            if (e.hp > 0 && sweptHit(b.pos, next, b.radius, e.pos, e.radius)) {
                e.hp--;
                b.dead = true;
                if (e.hp == 0) spawnDrops(e.pos, pickups);
                break;
            }
        b.pos = next;
        if (b.pos.x < -100 || b.pos.x > WIDTH + 100 ||
            b.pos.y < -100 || b.pos.y > HEIGHT + 100) b.dead = true;
    }

    for (Pickup& k : pickups)
        if (overlap(p.pos, p.pickupRadius, k.pos, k.radius)) {
            k.taken = true;
            if (k.type == Drop::XP)     p.xp += 10;
            if (k.type == Drop::Coin)   p.coins += 1;
            if (k.type == Drop::Health) p.hp = min(p.hp + 10, 100);
        }

    auto prune = [](auto& v, auto pred) {
        v.erase(remove_if(v.begin(), v.end(), pred), v.end());
    };
    prune(enemies, [](const Enemy& e)  { return e.hp <= 0; });
    prune(bullets, [](const Bullet& b) { return b.dead; });
    prune(pickups, [](const Pickup& k) { return k.taken; });
}
