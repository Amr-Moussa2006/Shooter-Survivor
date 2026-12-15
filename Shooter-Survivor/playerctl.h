#pragma once
#include "Player.h"

Player& getPlayer();
void initPlayer(int worldW, int worldH);                      // call after glutCreateWindow
void updatePlayer();                                          // call every PLAYING tick
void drawPlayer();                                            // call right after drawWorld()
void playerKeyDown(unsigned char key, int x, int y);
void playerKeyUp(unsigned char key, int x, int y);            // register with glutKeyboardUpFunc
void playerMouseMove(int x, int y);                           // register with glutMotionFunc + glutPassiveMotionFunc
void playerMouseButton(int button, int state, int x, int y, bool playing);  // call at the top of mouse()
