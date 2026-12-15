#include <GL/glut.h>
#include "world.h"
#include "texture.h" 

unsigned int battleFieldTexture;

void initWorld()
{
    battleFieldTexture = loadTexture("Images/BattleField.png");
}

void updateWorld()
{
    // Update player, enemies and waves here.
}

void drawWorld()
{
    float x = (WIDTH - 1968) / 2.0f;
    float y = (HEIGHT - 1280) / 2.0f;
    drawTexture(battleFieldTexture, x, y, 1968, 1280);
}

