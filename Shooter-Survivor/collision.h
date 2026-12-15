#ifndef COLLISION_H
#define COLLISION_H

#include <vector>
#include "Player.h"   // Player
#include "Bullet.h"   // Bullet

// All sizes and speeds are in the world's pixel units (1672 x 906)
struct Vec2 { float x, y; };
struct Enemy  { Vec2 pos; float radius = 30; int hp = 30; int id = 0; };   // 30 hp = 3 hits of 10 damage
enum class Drop { XP, Coin, Health };
struct Pickup { Vec2 pos; Drop type; float radius = 16; bool taken = false; };

bool overlap(Vec2 a, float ra, Vec2 b, float rb);
bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc);

// Bullets must already have been moved this frame (updatePlayer does that).
void updateCollisions(Player& p, std::vector<Enemy>& enemies,
                      std::vector<Bullet>& bullets,
                      std::vector<Pickup>& pickups, float dt);

#endif
