#ifndef COLLISION_H
#define COLLISION_H

#include <vector>
#include "Player.h"   // Player
#include "Bullet.h"   // Bullet
#include "enemy.h"    // Vec2, Enemy, EnemyProjectile
using namespace std;

// All sizes and speeds are in the world's pixel units (1672 x 906)
enum class Drop { Ammo, Coin, Health };
struct Pickup { Vec2 pos; Drop type; float radius = Player::DROP_RADIUS; bool taken = false; };

bool overlap(Vec2 a, float ra, Vec2 b, float rb);
bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc);

// Bullets must already have been moved this frame (updatePlayer does that).
void updateCollisions(Player& p, vector<Enemy>& enemies,
                      vector<Bullet>& bullets,
                      vector<EnemyProjectile>& projectiles,
                      vector<Pickup>& pickups, float dt);

#endif
