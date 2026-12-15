#ifndef COLLISION_H
#define COLLISION_H

#include <vector>
#include "Player.h"   // Player
#include "Bullet.h"   // Bullet
using namespace std;

// All sizes and speeds are in the world's pixel units (1672 x 906)
struct Vec2 { float x, y; };
const int ENEMY_HITS_TO_KILL = 3;
// hp follows the player's base damage, so it always takes ENEMY_HITS_TO_KILL hits
struct Enemy  { Vec2 pos; float radius = 30; int hp = ENEMY_HITS_TO_KILL * Player::BASE_DAMAGE; int id = 0; };
enum class Drop { Ammo, Coin, Health };
struct Pickup { Vec2 pos; Drop type; float radius = Player::DROP_RADIUS; bool taken = false; };

bool overlap(Vec2 a, float ra, Vec2 b, float rb);
bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc);

// Bullets must already have been moved this frame (updatePlayer does that).
void updateCollisions(Player& p, vector<Enemy>& enemies,
                      vector<Bullet>& bullets,
                      vector<Pickup>& pickups, float dt);

#endif
