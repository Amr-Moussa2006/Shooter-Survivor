#include <windows.h>
#include <GL/glut.h>
#include <cctype>
#include <cmath>
#include <vector>
#include "Player.h"
#include "texture.h"
#include "playerctl.h"
#include "world.h"
using namespace std;

extern int windowW, windowH;   // defined in main.cpp


static Player player;
static PlayerInput in;
static vector<Bullet> bullets;
static bool mouseHeld = false, spaceHeld = false;
static bool reloadKey = false, reloadMouse = false;   // R and right mouse button
static int worldW = WIDTH, worldH = HEIGHT;
static unsigned int playerTex = 0;
static const float spriteW = 110.0f, spriteH = 110.0f;
static const float RANGE = 150.0f;        // auto-fire radius, in world units
static const bool AUTO_FIRE = true;       // shoot enemies in RANGE when not firing manually

void initPlayer(int w, int h) {
    worldW = w; worldH = h;
    playerTex = loadTexture("Images/player.png");
    setBulletWorld(w, h);
    resetPlayer();
}

void resetPlayer() {
    player = Player{};
    player.hp = player.maxHp;
    player.x = 1968.0f / 2.0f;
    player.y = 1280.0f / 2.0f;
    bullets.clear();
}

Player& getPlayer() { return player; }
vector<Bullet>& getBullets() { return bullets; }

void playerKeyDown(unsigned char k, int, int) {
    switch (tolower(k)) {
    case 'w': in.up = true; break;
    case 's': in.down = true; break;
    case 'a': in.left = true; break;
    case 'd': in.right = true; break;
    case 'r': reloadKey = true; break;
    case ' ': spaceHeld = true; break;
    }
}

void playerKeyUp(unsigned char k, int, int) {
    switch (tolower(k)) {
    case 'w': in.up = false; break;
    case 's': in.down = false; break;
    case 'a': in.left = false; break;
    case 'd': in.right = false; break;
    case 'r': reloadKey = false; break;
    case ' ': spaceHeld = false; break;
    }
}

void playerMouseMove(int x, int y) {
    // same conversion main.cpp uses: window pixels -> world, y flipped
    in.aimX = x * (float)WIDTH / windowW + camX;
    in.aimY = (windowH - y) * (float)HEIGHT / windowH + camY;
}

void playerMouseButton(int button, int state, int x, int y, bool playing) {
    playerMouseMove(x, y);
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_UP) mouseHeld = false;   // releases always count
        else mouseHeld = playing;                  // presses only count in-game
    }
    else if (button == GLUT_RIGHT_BUTTON) {        // mouse button 2: reload
        reloadMouse = (state == GLUT_DOWN) && playing;
    }
}

void updatePlayer() {
    const float dt = FRAME_DT;

    // Manual fire (mouse / space) aims at the cursor. Otherwise, auto-fire at enemies in RANGE.
    in.reload = reloadKey || reloadMouse;
    in.targets.clear();
    bool manual = mouseHeld || spaceHeld;
    if (AUTO_FIRE && !manual)
        getEnemyAngles(player.x, player.y, RANGE, in.targets);
    in.fire = manual || !in.targets.empty();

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
    // plain shapes below must not be textured
    glDisable(GL_TEXTURE_2D);

    // bullets
    glPointSize(8);
    glColor3f(1, 1, 0);
    glBegin(GL_POINTS);
    for (const Bullet& b : bullets) glVertex2f(b.x, b.y);
    glEnd();

    // character - blinks while invulnerable so a hit is still visible with the hitbox hidden
    bool blinkOff = player.invuln > 0 && ((int)(player.invuln * 10) % 2 == 0);
    if (blinkOff) return;

    glPushMatrix();
    glTranslatef(player.x, player.y, 0);
    if (playerTex != 0) {
        drawTexture(playerTex, -spriteW * 0.5f, -spriteH * 0.5f, spriteW, spriteH);
    } else {
        glColor3f(0.2f, 0.8f, 1);
        glBegin(GL_TRIANGLES);
        glVertex2f(20, 0); glVertex2f(-12, 12); glVertex2f(-12, -12);
        glEnd();
    }
    glPopMatrix();
}
