#include "collision.h"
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

// Drop chances come from the player (luck upgrades), spacing from the drop size
static void spawnDrops(Vec2 at, vector<Pickup>& pickups, const Player& p) {
    const float spread = Player::DROP_RADIUS * 2.5f;
    if (rand() % 100 < p.ammoDropChance)   pickups.push_back({ at, Drop::Ammo });
    if (rand() % 100 < p.coinDropChance)   pickups.push_back({ { at.x + spread, at.y }, Drop::Coin });
    if (rand() % 100 < p.healthDropChance) pickups.push_back({ { at.x - spread, at.y }, Drop::Health });
}

void updateCollisions(Player& p, vector<Enemy>& enemies, vector<Bullet>& bullets,
                      vector<EnemyProjectile>& projectiles,
                      vector<Pickup>& pickups, float dt) {
    // enemies touching the player
    p.tickInvuln(dt);
    // if several touch at once, the strongest one counts
    int contact = 0;
    for (const Enemy& e : enemies)
        if (p.touches(e.pos.x, e.pos.y, e.radius))
            contact = max(contact, e.damage);
    if (contact > 0)
        p.takeHit(contact);     // Player decides if it lands (invuln)

    // enemy projectiles vs the player (swept, like our own bullets)
    for (EnemyProjectile& s : projectiles) {
        Vec2 from = { s.pos.x - s.vel.x * dt, s.pos.y - s.vel.y * dt };
        if (sweptHit(from, s.pos, s.radius, { p.x, p.y }, p.radius)) {
            p.takeHit(s.damage);
            s.alive = false;
        }
        else if (s.life <= 0) s.alive = false;
    }

    // bullets vs enemies (swept, so fast bullets can't tunnel through)
    for (Bullet& b : bullets) {
        if (!b.alive) continue;
        Vec2 from = { b.x - b.sx * dt, b.y - b.sy * dt };
        Vec2 to   = { b.x, b.y };
        for (Enemy& e : enemies) {
            if (e.hp <= 0) continue;
            if (!sweptHit(from, to, b.radius, e.pos, e.radius)) continue;
            if (!bulletHit(b, e.id)) continue;            // same enemy as last hit
            e.hp -= b.damage;
            if (e.hp <= 0) spawnDrops(e.pos, pickups, p);
            if (!b.alive) break;                          // non-piercing bullet is used up
        }
    }

    // pickups
    for (Pickup& k : pickups)
        if (p.canPickUp(k.pos.x, k.pos.y, k.radius)) {
            k.taken = true;
            if (k.type == Drop::Ammo)   p.ammoPickup();
            if (k.type == Drop::Coin)   p.coinPickup();
            if (k.type == Drop::Health) p.healPickup();
        }

    auto prune = [](auto& v, auto pred) {
        v.erase(remove_if(v.begin(), v.end(), pred), v.end());
    };
    prune(enemies, [](const Enemy& e)  { return e.hp <= 0; });
    prune(bullets, [](const Bullet& b) { return !b.alive; });
    prune(pickups, [](const Pickup& k) { return k.taken; });
    prune(projectiles, [](const EnemyProjectile& s) { return !s.alive; });
}
