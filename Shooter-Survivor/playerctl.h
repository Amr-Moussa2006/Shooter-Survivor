#pragma once
#include <vector>
#include "Player.h"
using namespace std;

Player& getPlayer();
vector<Bullet>& getBullets();                            // bullets live here; world.cpp uses them for collisions
void initPlayer(int worldW, int worldH);                      // call after glutCreateWindow
void resetPlayer();                                           // new game: full hp/ammo, centred, no bullets
void updatePlayer();                                          // call every PLAYING tick, BEFORE updateWorld()
void drawPlayer();                                            // call right after drawWorld()
void playerKeyDown(unsigned char key, int x, int y);
void playerKeyUp(unsigned char key, int x, int y);            // call from the key-up callback
void playerMouseMove(int x, int y);                           // call from the motion + passive motion callbacks
void playerMouseButton(int button, int state, int x, int y, bool playing);  // call at the top of mouse()
