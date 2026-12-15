#ifndef WORLD_H
#define WORLD_H

void initWorld();
void resetWorld();      // call when a new game starts
void updateWorld();
void drawWorld();

bool isPlayerDead();

// Input forwarded from main.cpp (coordinates are in world units)
void worldKey(unsigned char key, bool down);
void worldMouseMove(int x, int y);
void worldMouseButton(bool down);

#endif
