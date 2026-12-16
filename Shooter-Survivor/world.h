#ifndef WORLD_H
#define WORLD_H

#include <vector>
#include "Player.h"
using namespace std;

extern float camX;
extern float camY;

void initWorld();
void resetWorld();      // call when a new game starts (also resets the player)
void updateWorld();     // call every PLAYING tick, after updatePlayer()
void startRound();      // clears leftover enemies so the new round's stats apply
void drawWorld();
static void updateCamera(const Player&);

bool isPlayerDead();

// Angles (radians) from (px, py) to every enemy within `range` - used for auto-fire
void getEnemyAngles(float px, float py, float range, vector<float>& angles);

#endif
