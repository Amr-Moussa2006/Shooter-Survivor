
#ifndef PICKUP_H
#define PICKUP_H

enum PickupType
{
    COIN,
    HEALTH,
    AMMO,
    TEMP_BUFF
};

struct PlayerPickupStats
{
    int coins;
    float health;
    float maxHealth;
    int ammo;
    float buffTimer;
};

void initPickupTextures();

void spawnRandomPickup(float x, float y);

void updatePickups(
    float playerX,
    float playerY,
    float dt,
    PlayerPickupStats& player
);

void drawPickups();

void clearPickups();

#endif

