#ifndef SHOP_H
#define SHOP_H

#include <string>
#include <vector>
#include "Player.h"
enum class UpgradeType {
    MAX_AMMO,
    MAX_HEALTH,
    SPEED,
    PICKUP_RANGE,
    RELOAD_TIME,
    DAMAGE
};

enum class ProjectileType {
    STANDARD,
    PIERCING,
    RICOCHET
};

struct ShopItem {
    UpgradeType type;
    std::string title;
    std::string description;
    int cost;
    bool purchased;
};

struct ProjectileOption {
    ProjectileType type;
    std::string name;
    std::string desc;
    int cost;
    bool unlocked;
};

void initShop();     // Call once at startup
void resetShop();    // Call when starting a New Game so unlocks reset
void rollShopItems();
void drawShop(int playerCoins, int currentRound);

bool handleShopClick(float x, float y, int& playerCoins,
    int& maxAmmo, int& ammo,
    int& maxHp, int& hp,
    float& speed,
    float& pickupRadius,
    float& reloadTime,
    int& damage,
    int& pierce,
    int& bounces);

#endif