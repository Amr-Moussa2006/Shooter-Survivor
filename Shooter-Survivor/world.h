#ifndef WORLD_H
#define WORLD_H

#include <vector>
using namespace std;

void initWorld();
void resetWorld();      // call when a new game starts (also resets the player)
void updateWorld();     // call every PLAYING tick, after updatePlayer()
void drawWorld();

bool isPlayerDead();

// Angles (radians) from (px, py) to every enemy within `range` - used for auto-fire
void getEnemyAngles(float px, float py, float range, vector<float>& angles);

#endif
