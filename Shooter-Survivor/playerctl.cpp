#include <windows.h>
#include <GL/glut.h>
#include <cctype>
#include <cmath>
#include <vector>
#include "Player.h"
#include "texture.h"
#include "playerctl.h"

extern int windowW, windowH;   // defined in main.cpp


static Player player;
static PlayerInput in;
static std::vector<Bullet> bullets;
static bool mouseHeld = false, spaceHeld = false;
static int worldW = 1, worldH = 1;
static unsigned int playerTex = 0;
static const float spriteW = 110.0f, spriteH = 110.0f;
static const float RANGE = 150.0f;   // auto-fire radius, in world units

void initPlayer(int w, int h) {
    worldW = w; worldH = h;
    player.x = w / 2.0f;
    player.y = h / 2.0f;
    playerTex = loadTexture("Images/player.png");
    setBulletWorld(w, h);
}

Player& getPlayer() { return player; }

void playerKeyDown(unsigned char k, int, int) {
    switch (std::tolower(k)) {
    case 'w': in.up = true; break;
    case 's': in.down = true; break;
    case 'a': in.left = true; break;
    case 'd': in.right = true; break;
    case 'r': in.reload = true; break;
    case ' ': spaceHeld = true; break;
    }
}

void playerKeyUp(unsigned char k, int, int) {
    switch (std::tolower(k)) {
    case 'w': in.up = false; break;
    case 's': in.down = false; break;
    case 'a': in.left = false; break;
    case 'd': in.right = false; break;
    case 'r': in.reload = false; break;
    case ' ': spaceHeld = false; break;
    }
}

void playerMouseMove(int x, int y) {
    // same conversion main.cpp uses: window pixels -> world, y flipped
    in.aimX = x * (float)worldW / windowW;
    in.aimY = worldH - y * (float)worldH / windowH;
}

void playerMouseButton(int button, int state, int x, int y, bool playing) {
    playerMouseMove(x, y);
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_UP) mouseHeld = false;   // releases always count
        else mouseHeld = playing;                  // presses only count in-game
    }
}

void updatePlayer() {
    const float dt = 0.016f;   // main's timer runs every 16 ms

    in.targets.clear();

    player.update(in, dt, bullets);
    updateBullets(bullets, dt);

    // keep the player inside the world
    const float mx = spriteW * 0.5f, my = spriteH * 0.5f;
    if (player.x < mx) player.x = mx;
    if (player.x > worldW - mx) player.x = worldW - mx;
    if (player.y < my) player.y = my;
    if (player.y > worldH - my) player.y = worldH - my;
}

void drawPlayer() {
    // main.cpp enables GL_TEXTURE_2D globally, which would tint our plain shapes
    glDisable(GL_TEXTURE_2D);


    // bullets
    glPointSize(6);
    glColor3f(1, 1, 0);
    glBegin(GL_POINTS);
    for (const Bullet& b : bullets) glVertex2f(b.x, b.y);
    glEnd();

    // character
    glPushMatrix();
    glTranslatef(player.x, player.y, 0);
    if (playerTex != 0) {
        glEnable(GL_TEXTURE_2D);
        glColor3f(1, 1, 1);
        drawTexture(playerTex, -spriteW * 0.5f, -spriteH * 0.5f, spriteW, spriteH);
    } else {
        glColor3f(0.2f, 0.8f, 1);
        glBegin(GL_TRIANGLES);
        glVertex2f(20, 0); glVertex2f(-12, 12); glVertex2f(-12, -12);
        glEnd();
    }
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);   // restore main's global setting
}
