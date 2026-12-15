#ifndef COLLISION_H
#define COLLISION_H

#include <vector>

struct Vec2 { float x, y; };

// All sizes and speeds are in your world's pixel units (1672 x 906)
struct Player { Vec2 pos{ 836, 453 }; float radius = 30, pickupRadius = 130; int hp = 100; float invuln = 0; int xp = 0, coins = 0; };
struct Enemy  { Vec2 pos; float radius = 30; int hp = 3; };
struct Bullet { Vec2 pos, vel; float radius = 6; bool dead = false; };
enum class Drop { XP, Coin, Health };
struct Pickup { Vec2 pos; Drop type; float radius = 16; bool taken = false; };

bool overlap(Vec2 a, float ra, Vec2 b, float rb);
bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc);
void updateCollisions(Player& p, std::vector<Enemy>& enemies,
                      std::vector<Bullet>& bullets,
                      std::vector<Pickup>& pickups, float dt);

#endif
