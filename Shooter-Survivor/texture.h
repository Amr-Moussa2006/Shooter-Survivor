#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
using namespace std;

struct ButtonImage
{
    unsigned char* pixels;
    int width;
    int height;
};

ButtonImage loadButtonImage(const char* path);

const int WIDTH = 1672;
const int HEIGHT = 906;

// Fixed timestep used by every update (main's timer runs every 16 ms)
const float FRAME_DT = 0.016f;

unsigned int loadTexture(const char* path);

void drawTexture(
    unsigned int texture,
    float x, float y,
    float width, float height
);

#endif
