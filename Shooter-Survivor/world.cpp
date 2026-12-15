#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include "world.h"
#include "texture.h"
#include "collision.h"
using namespace std;

unsigned int battleFieldTexture;

static Player player;
static vector<Enemy> enemies;
static vector<Bullet> bullets;
static vector<Pickup> pickups;

static bool keyW, keyA, keyS, keyD, mouseHeld;
static Vec2 aimPoint = { 0, 0 };
static float spawnTimer = 2.0f, shootCooldown = 0;

static const float DT = 1.0f / 60.0f;   // update() runs about every 16 ms

void initWorld()
{
    battleFieldTexture = loadTexture("Images/BattleField.png");
    srand((unsigned)time(nullptr));
    resetWorld();
}

void resetWorld()
{
    player = Player{};
    bullets.clear();
    pickups.clear();
    enemies = { {{100, 800}}, {{1500, 800}}, {{1400, 100}} };
    spawnTimer = 2.0f;
    shootCooldown = 0;
}

bool isPlayerDead() { return player.hp <= 0; }

void worldKey(unsigned char key, bool down)
{
    switch (tolower(key)) {
    case 'w': keyW = down; break;
    case 'a': keyA = down; break;
    case 's': keyS = down; break;
    case 'd': keyD = down; break;
    }
}

void worldMouseMove(int x, int y) { aimPoint = { (float)x, (float)y }; }
void worldMouseButton(bool down)  { mouseHeld = down; }

void updateWorld()
{
    // Movement, kept inside the screen
    const float speed = 350;
    if (keyA) player.pos.x -= speed * DT;
    if (keyD) player.pos.x += speed * DT;
    if (keyS) player.pos.y -= speed * DT;
    if (keyW) player.pos.y += speed * DT;
    player.pos.x = fmaxf(player.radius, fminf(WIDTH  - player.radius, player.pos.x));
    player.pos.y = fmaxf(player.radius, fminf(HEIGHT - player.radius, player.pos.y));

    // Shooting toward the mouse
    shootCooldown -= DT;
    float dx = aimPoint.x - player.pos.x, dy = aimPoint.y - player.pos.y;
    float len = hypotf(dx, dy);
    if (mouseHeld && shootCooldown <= 0 && len > 0) {
        bullets.push_back({ player.pos, { dx / len * 1200, dy / len * 1200 } });
        shootCooldown = 0.15f;
    }

    // Enemy spawning: every 2 seconds, up to 15, just off screen
    spawnTimer -= DT;
    if (spawnTimer <= 0) {
        spawnTimer = 2.0f;
        if (enemies.size() < 15) {
            float angle = rand() / (float)RAND_MAX * 6.2831853f;
            float dist = hypotf(WIDTH, HEIGHT) / 2 + 60;
            enemies.push_back({ { WIDTH / 2 + cosf(angle) * dist,
                                  HEIGHT / 2 + sinf(angle) * dist } });
        }
    }

    // Enemies chase the player
    for (Enemy& e : enemies) {
        float ex = player.pos.x - e.pos.x, ey = player.pos.y - e.pos.y;
        float d = hypotf(ex, ey);
        if (d > 1) { e.pos.x += ex / d * 90 * DT; e.pos.y += ey / d * 90 * DT; }
    }

    updateCollisions(player, enemies, bullets, pickups, DT);
}

static void drawCircle(Vec2 c, float r, GLenum mode = GL_LINE_LOOP)
{
    glBegin(mode);
    for (int i = 0; i < 32; i++) {
        float a = i * 6.2831853f / 32;
        glVertex2f(c.x + cosf(a) * r, c.y + sinf(a) * r);
    }
    glEnd();
}

static void drawText(float x, float y, const string& s)
{
    glRasterPos2f(x, y);
    for (char c : s) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawWorld()
{
    float x = (WIDTH - 1968) / 2.0f;
    float y = (HEIGHT - 1280) / 2.0f;
    drawTexture(battleFieldTexture, x, y, 1968, 1280);

    // Hitboxes (delete these lines once you have sprites)
    glLineWidth(2);
    if (player.invuln > 0) glColor3f(1, 0.3f, 0.3f); else glColor3f(0.2f, 1, 0.2f);
    drawCircle(player.pos, player.radius);
    glColor3f(0.3f, 0.5f, 1);
    drawCircle(player.pos, player.pickupRadius);

    glColor3f(1, 0.2f, 0.2f);
    for (const Enemy& e : enemies) drawCircle(e.pos, e.radius);
    glColor3f(1, 1, 0);
    for (const Bullet& b : bullets) drawCircle(b.pos, b.radius, GL_POLYGON);

    for (const Pickup& k : pickups) {
        if (k.type == Drop::XP)        glColor3f(0.8f, 0.3f, 1);
        else if (k.type == Drop::Coin) glColor3f(1, 0.6f, 0);
        else                           glColor3f(0, 1, 1);
        drawCircle(k.pos, k.radius);
    }

    // HUD
    glColor3f(0.2f, 0.2f, 0.2f);
    glRectf(20, HEIGHT - 50, 320, HEIGHT - 20);
    glColor3f(0.2f, 1, 0.2f);
    glRectf(20, HEIGHT - 50, 20 + 3.0f * (player.hp > 0 ? player.hp : 0), HEIGHT - 20);
    glColor3f(1, 1, 1);
    drawText(20, HEIGHT - 75, "XP: " + to_string(player.xp) + "   Coins: " + to_string(player.coins));
}
