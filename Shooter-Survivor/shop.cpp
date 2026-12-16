#include <GL/glut.h>
#include <algorithm>
#include <random>
#include <ctime>
#include "shop.h"
#include "menu.h"    // for drawOverlay()
#include "texture.h" // for WIDTH and HEIGHT

static std::vector<ShopItem> allUpgrades;
static std::vector<ShopItem> currentOfferings;
static std::vector<ProjectileOption> projectileOptions;
static ProjectileType equippedProjectile = ProjectileType::STANDARD;

static std::mt19937 rng((unsigned int)std::time(nullptr));

// Stat card layout (shifted slightly up to make room for projectile row)
const int NUM_CARDS = 3;
const float CARD_W = 360.0f;
const float CARD_H = 310.0f;
const float CARD_GAP = 60.0f;
const float START_X = (WIDTH - (NUM_CARDS * CARD_W + (NUM_CARDS - 1) * CARD_GAP)) / 2.0f;
const float CARD_Y = HEIGHT - 180.0f - CARD_H;

// Persistent Projectile Buttons layout (3 buttons in a row)
const float PROJ_W = 360.0f;
const float PROJ_H = 125.0f;
const float PROJ_Y = CARD_Y - 175.0f;

// Next Round button layout
const float NEXT_W = 320.0f;
const float NEXT_H = 75.0f;
const float NEXT_X = (WIDTH - NEXT_W) / 2.0f;
const float NEXT_Y = PROJ_Y - 110.0f;

static void drawText(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_18) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

static void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

static void applyProjectileStats(ProjectileType type, int& pierce, int& bounces) {
    equippedProjectile = type;
    if (type == ProjectileType::STANDARD) {
        pierce = 0;
        bounces = 0;
    }
    else if (type == ProjectileType::PIERCING) {
        pierce = 2;   // Passes through up to 2 extra enemies
        bounces = 0;
    }
    else if (type == ProjectileType::RICOCHET) {
        pierce = 0;
        bounces = 3;  // Bounces off walls up to 3 times
    }
}

void resetShop() {
    equippedProjectile = ProjectileType::STANDARD;
    projectileOptions = {
        { ProjectileType::STANDARD, "Standard Ammo", "Normal bullets",         0,  true },
        { ProjectileType::PIERCING, "Piercing Ammo", "Hits +2 extra enemies",  25, false },
        { ProjectileType::RICOCHET, "Ricochet Ammo", "Bounces 3x off walls",   25, false }
    };
    rollShopItems();
}

void initShop() {
    allUpgrades = {
        { UpgradeType::MAX_AMMO,     "Extended Mag",    "+4 Max Ammo",        10, false },
        { UpgradeType::MAX_HEALTH,   "Hearty Potato",   "+25 Max HP & Heal",  12, false },
        { UpgradeType::SPEED,        "Running Shoes",   "+40 Move Speed",     10, false },
        { UpgradeType::PICKUP_RANGE, "Magnet",          "+50 Pickup Range",    8, false },
        { UpgradeType::RELOAD_TIME,  "Quick Hands",     "-15% Reload Time",   15, false },
        { UpgradeType::DAMAGE,       "Heavy Caliber",   "+5 Bullet Damage",   15, false }
    };
    resetShop();
}

void rollShopItems() {
    currentOfferings.clear();
    std::vector<ShopItem> pool = allUpgrades;
    std::shuffle(pool.begin(), pool.end(), rng);
    for (int i = 0; i < NUM_CARDS; i++) {
        pool[i].purchased = false;
        currentOfferings.push_back(pool[i]);
    }
}

void drawShop(int playerCoins, int currentRound) {
    drawOverlay();
    glDisable(GL_TEXTURE_2D);

    // Header
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(WIDTH / 2.0f - 140.0f, HEIGHT - 75.0f,
        "ROUND " + std::to_string(currentRound) + " COMPLETE - SHOP",
        GLUT_BITMAP_TIMES_ROMAN_24);

    glColor3f(1.0f, 0.85f, 0.1f);
    drawText(WIDTH / 2.0f - 65.0f, HEIGHT - 115.0f,
        "Coins: " + std::to_string(playerCoins),
        GLUT_BITMAP_HELVETICA_18);

    // 1. Draw the 3 Random Stat Upgrade Cards
    for (int i = 0; i < NUM_CARDS; i++) {
        float cx = START_X + i * (CARD_W + CARD_GAP);
        const ShopItem& item = currentOfferings[i];

        if (item.purchased)
            drawRect(cx, CARD_Y, CARD_W, CARD_H, 0.15f, 0.15f, 0.18f);
        else
            drawRect(cx, CARD_Y, CARD_W, CARD_H, 0.22f, 0.24f, 0.30f);

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(cx + 25.0f, CARD_Y + CARD_H - 50.0f, item.title, GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(0.75f, 0.9f, 1.0f);
        drawText(cx + 25.0f, CARD_Y + CARD_H / 2.0f, item.description);

        if (item.purchased) {
            glColor3f(0.4f, 0.9f, 0.4f);
            drawText(cx + 25.0f, CARD_Y + 35.0f, "PURCHASED");
        }
        else {
            if (playerCoins >= item.cost) glColor3f(1.0f, 0.85f, 0.1f);
            else glColor3f(0.9f, 0.3f, 0.3f);
            drawText(cx + 25.0f, CARD_Y + 35.0f, "Cost: " + std::to_string(item.cost) + " Coins");
        }
    }

    // 2. Section Label for Persistent Projectile Buttons
    glColor3f(0.85f, 0.85f, 0.9f);
    drawText(START_X, PROJ_Y + PROJ_H + 12.0f, "PROJECTILE TYPE (Unlock once, switch anytime):");

    // Draw the 3 Persistent Projectile Buttons
    for (int i = 0; i < 3; i++) {
        float px = START_X + i * (PROJ_W + CARD_GAP);
        const ProjectileOption& opt = projectileOptions[i];
        bool isEquipped = (opt.type == equippedProjectile);

        // Highlight equipped button in blue/teal, unlocked in slate, locked in dark gray
        if (isEquipped)
            drawRect(px, PROJ_Y, PROJ_W, PROJ_H, 0.18f, 0.42f, 0.55f);
        else if (opt.unlocked)
            drawRect(px, PROJ_Y, PROJ_W, PROJ_H, 0.24f, 0.26f, 0.32f);
        else
            drawRect(px, PROJ_Y, PROJ_W, PROJ_H, 0.16f, 0.17f, 0.20f);

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(px + 20.0f, PROJ_Y + PROJ_H - 35.0f, opt.name, GLUT_BITMAP_HELVETICA_18);

        glColor3f(0.75f, 0.9f, 1.0f);
        drawText(px + 20.0f, PROJ_Y + PROJ_H - 65.0f, opt.desc);

        // Status / Price line
        if (isEquipped) {
            glColor3f(0.4f, 1.0f, 0.6f);
            drawText(px + 20.0f, PROJ_Y + 18.0f, "EQUIPPED");
        }
        else if (opt.unlocked) {
            glColor3f(0.8f, 0.9f, 1.0f);
            drawText(px + 20.0f, PROJ_Y + 18.0f, "UNLOCKED - Click to Equip (Free)");
        }
        else {
            if (playerCoins >= opt.cost) glColor3f(1.0f, 0.85f, 0.1f);
            else glColor3f(0.9f, 0.3f, 0.3f);
            drawText(px + 20.0f, PROJ_Y + 18.0f, "Unlock: " + std::to_string(opt.cost) + " Coins");
        }
    }

    // 3. Next Round Button
    drawRect(NEXT_X, NEXT_Y, NEXT_W, NEXT_H, 0.2f, 0.65f, 0.3f);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(NEXT_X + 95.0f, NEXT_Y + 30.0f, "NEXT ROUND", GLUT_BITMAP_HELVETICA_18);

    glEnable(GL_TEXTURE_2D);
}

bool handleShopClick(float x, float y, int& playerCoins,
    int& maxAmmo, int& ammo,
    int& maxHp, int& hp,
    float& speed,
    float& pickupRadius,
    float& reloadTime,
    int& damage,
    int& pierce,
    int& bounces) {
    // 1. Check Stat Card clicks
    for (int i = 0; i < NUM_CARDS; i++) {
        float cx = START_X + i * (CARD_W + CARD_GAP);
        ShopItem& item = currentOfferings[i];

        if (!item.purchased &&
            x >= cx && x <= cx + CARD_W &&
            y >= CARD_Y && y <= CARD_Y + CARD_H) {

            if (playerCoins >= item.cost) {
                playerCoins -= item.cost;
                item.purchased = true;

                switch (item.type) {
                case UpgradeType::MAX_AMMO:
                    maxAmmo += 4;
                    ammo = maxAmmo;
                    break;
                case UpgradeType::MAX_HEALTH:
                    maxHp += 25;
                    hp = std::min(hp + 25, maxHp);
                    break;
                case UpgradeType::SPEED:
                    speed += 40.0f;
                    break;
                case UpgradeType::PICKUP_RANGE:
                    pickupRadius += 50.0f;
                    break;
                case UpgradeType::RELOAD_TIME:
                    reloadTime = std::max(0.2f, reloadTime * 0.85f);
                    break;
                case UpgradeType::DAMAGE:
                    damage += 5;
                    break;
                }
            }

            if (x >= NEXT_X && x <= NEXT_X + NEXT_W &&
                y >= NEXT_Y && y <= NEXT_Y + NEXT_H) {
                return true;
            }

            return false;
        }
    }

    // 2. Check Persistent Projectile Button clicks
    for (int i = 0; i < 3; i++) {
        float px = START_X + i * (PROJ_W + CARD_GAP);
        ProjectileOption& opt = projectileOptions[i];

        if (x >= px && x <= px + PROJ_W &&
            y >= PROJ_Y && y <= PROJ_Y + PROJ_H) {

            if (opt.unlocked) {
                // Already unlocked -> switch for free
                applyProjectileStats(opt.type, pierce, bounces);
            }
            else if (playerCoins >= opt.cost) {
                // First time -> pay once, mark unlocked, and equip immediately
                playerCoins -= opt.cost;
                opt.unlocked = true;
                applyProjectileStats(opt.type, pierce, bounces);
            }
            return false;
        }
    }

    // 3. Check Next Round button click
    if (x >= NEXT_X && x <= NEXT_X + NEXT_W &&
        y >= NEXT_Y && y <= NEXT_Y + NEXT_H) {
        return true;
    }

    return false;
}