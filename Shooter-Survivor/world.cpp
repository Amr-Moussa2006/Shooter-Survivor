#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>
#include "world.h"
#include "texture.h"
#include "collision.h"
#include "playerctl.h"

extern float roundTimer;
extern int currentRound;

using namespace std;

// Debug: draw the player's body hitbox and pickup-range rings
static const bool SHOW_PLAYER_HITBOX = false;
static const bool SHOW_ENEMY_HITBOXES = false;   // enemy + projectile hitboxes

unsigned int battleFieldTexture;

// Drop images, same order as the Drop enum (Ammo, Coin, Health)
static unsigned int dropTextures[3] = { 0, 0, 0 };
// Where the item sits inside its 1024x1024 image (pixels from the top-left)
struct DropSprite { float centerX, centerY, size; };
static const DropSprite DROP_SPRITES[3] = {
    { 526, 566, 601 },    // Ammo
    { 521, 470, 768 },    // Coin
    { 512, 512, 558 },    // Health
};
static const float DROP_DRAW_SIZE = 42.0f;   // on-screen size of a drop

static const float MAP_W = 1968.0f;
static const float MAP_H = 1280.0f;
float camX = 0.0f;
float camY = 0.0f;

static vector<Enemy> enemies;
static vector<Pickup> pickups;
static vector<EnemyProjectile> enemyProjectiles;
static float spawnTimer = 2.0f; // reste to 2.0f after finishig testing
static int nextEnemyId = 1;

static void drawCenteredText(float y, const std::string& text, void* font) {
    int textWidth = 0;
    for (char c : text) {
        textWidth += glutBitmapWidth(font, c);
    }
    float x = (WIDTH - textWidth) / 2.0f;
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

static void spawnEnemy(float x, float y)
{
    enemies.push_back(makeEnemy({ x, y }, randomEnemyType(), currentRound, nextEnemyId++));
}

void initWorld()
{
    battleFieldTexture = loadTexture("Images/BattleField.png");
    initEnemyTextures();
    dropTextures[(int)Drop::Ammo]   = loadTexture("Images/Ammo.png");
    dropTextures[(int)Drop::Coin]   = loadTexture("Images/Coins.png");
    dropTextures[(int)Drop::Health] = loadTexture("Images/Health.png");
    srand((unsigned)time(nullptr));
    resetWorld();
}

void resetWorld()
{
    resetPlayer();
    pickups.clear();
    startRound();
    spawnEnemy(100, 800);
    spawnEnemy(1500, 800);
    spawnEnemy(1400, 100);
    spawnTimer = 2.0f; // reste to 2.0f after finishig testing
}

void startRound()
{
    enemies.clear();
    enemyProjectiles.clear();
}

bool isPlayerDead() { return getPlayer().hp <= 0; }

void getEnemyAngles(float px, float py, float range, vector<float>& angles)
{
    for (const Enemy& e : enemies) {
        float dx = e.pos.x - px, dy = e.pos.y - py;
        if (dx * dx + dy * dy <= range * range)
            angles.push_back(atan2f(dy, dx));
    }
}

void updateWorld()
{
    Player& player = getPlayer();

    // Enemy spawning: every 2 seconds, up to 15, just off screen
    spawnTimer -= FRAME_DT;
    if (spawnTimer <= 0) {
        spawnTimer = 2.0f; // reste to 2.0f after finishig testing
        if (enemies.size() < 100) {
            float angle = rand() / (float)RAND_MAX * 6.2831853f;
            float dist = hypotf((float)WIDTH, (float)HEIGHT) / 2 + 60;
            spawnEnemy(WIDTH / 2 + cosf(angle) * dist,
                       HEIGHT / 2 + sinf(angle) * dist);
        }
    }

    // Enemies chase, dash and shoot
    updateEnemies(enemies, enemyProjectiles, { player.x, player.y }, FRAME_DT);

    updateCollisions(player, enemies, getBullets(), enemyProjectiles, pickups, FRAME_DT);

    updateCamera(player);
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
    const Player& player = getPlayer();

    glPushMatrix();
    glTranslatef(-camX, -camY, 0.0f);

    drawTexture(battleFieldTexture, 0, 0, MAP_W, MAP_H);

    glLineWidth(2);

    if (SHOW_PLAYER_HITBOX) {
        if (player.invuln > 0)
            glColor3f(1, 0.3f, 0.3f);
        else
            glColor3f(0.2f, 1, 0.2f);

        drawCircle({ player.x, player.y }, player.radius);

        glColor3f(0.3f, 0.5f, 1);
        drawCircle({ player.x, player.y }, player.pickupRadius);
    }

    drawEnemies(enemies);
    drawEnemyProjectiles(enemyProjectiles);

    if (SHOW_ENEMY_HITBOXES) {
        glColor3f(1, 0.2f, 0.2f);
        for (const Enemy& e : enemies)
            drawCircle(e.pos, e.radius);
        glColor3f(1, 1, 1);
        for (const EnemyProjectile& s : enemyProjectiles)
            drawCircle(s.pos, s.radius);
    }

    for (const Pickup& k : pickups) {
        const DropSprite& d = DROP_SPRITES[(int)k.type];
        float scale = DROP_DRAW_SIZE / d.size;
        drawTexture(dropTextures[(int)k.type],
                    k.pos.x - d.centerX * scale,
                    k.pos.y - (1024 - d.centerY) * scale,   // y is flipped
                    1024 * scale, 1024 * scale);
    }

    drawPlayer();

    glPopMatrix();

    float hpFrac = player.maxHp > 0
        ? (float)(player.hp > 0 ? player.hp : 0) / player.maxHp
        : 0;

    glColor3f(0.2f, 0.2f, 0.2f);
    glRectf(20, HEIGHT - 50, 320, HEIGHT - 20);

    glColor3f(0.2f, 1, 0.2f);
    glRectf(20, HEIGHT - 50, 20 + 300 * hpFrac, HEIGHT - 20);

    glColor3f(1, 1, 1);
    drawText(20, HEIGHT - 75, "HP: " + to_string(player.hp) + "/" + to_string(player.maxHp)
        + "   Coins: " + to_string(player.coins));

    string ammo;
    if (player.reloadLeft > 0)
        ammo = "Reloading...   Reserve: " + to_string(player.reserveAmmo);
    else if (player.ammo <= 0 && player.reserveAmmo <= 0)
        ammo = "OUT OF AMMO - find an ammo drop!";
    else
        ammo = "Ammo: " + to_string(player.ammo) + " / " + to_string(player.reserveAmmo);

    drawText(20, HEIGHT - 100, ammo);

    glDisable(GL_TEXTURE_2D); // Essential so textures don't tint or hide bitmap text

    // 1. Round number at the top center
    glColor3f(1.0f, 1.0f, 1.0f);
    std::string roundStr = "ROUND " + std::to_string(currentRound);
    drawCenteredText(HEIGHT - 45.0f, roundStr, GLUT_BITMAP_TIMES_ROMAN_24);

    // 2. Countdown timer right below it (turns red in the last 5 seconds)
    int secondsLeft = std::max(0, (int)std::ceil(roundTimer));
    if (secondsLeft <= 5)
        glColor3f(1.0f, 0.3f, 0.3f);
    else
        glColor3f(1.0f, 0.9f, 0.2f);

    std::string timerStr = std::to_string(secondsLeft) + "s";
    drawCenteredText(HEIGHT - 80.0f, timerStr, GLUT_BITMAP_HELVETICA_18);

    glEnable(GL_TEXTURE_2D); // Re-enable textures for the next frame

}


static void updateCamera(const Player& player) {
    float targetX = player.x - WIDTH * 0.5f;
    float targetY = player.y - HEIGHT * 0.5f;

    float maxX = max(0.0f, MAP_W - WIDTH);
    float maxY = max(0.0f, MAP_H - HEIGHT);

    camX = clamp(targetX, 0.0f, maxX);
    camY = clamp(targetY, 0.0f, maxY);
}