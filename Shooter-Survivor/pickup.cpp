
#include <windows.h>
#include <GL/glut.h>

#include "pickup.h"
#include "texture.h"

#include <vector>
#include <cstdlib>
#include <cmath>
#include <iostream>

using namespace std;

// private to this file: collision.h has its own, different Pickup
namespace
{
    struct Pickup
    {
        float x, y;
        PickupType type;
        bool active;
        unsigned int texture;
    };
}

static vector<Pickup> pickups;

static unsigned int pickupTextures[4] = { 0, 0, 0, 0 };
void initPickupTextures()
{
    pickupTextures[COIN] =
        loadTexture("images\\Coins.png");

    pickupTextures[HEALTH] =
        loadTexture("images\\Health.png");

    pickupTextures[AMMO] =
        loadTexture("images\\Ammo.png");

    pickupTextures[TEMP_BUFF] =
        loadTexture("images\\Buff.png");

    cout << "Coin: " << pickupTextures[COIN] << endl;
    cout << "Health: " << pickupTextures[HEALTH] << endl;
    cout << "Ammo: " << pickupTextures[AMMO] << endl;
    cout << "Buff: " << pickupTextures[TEMP_BUFF] << endl;
}

void spawnRandomPickup(float x, float y)
{
    int randomNumber = rand() % 100;

    Pickup p;

    p.x = x;
    p.y = y;
    p.active = true;

    if (randomNumber < 40)
        p.type = COIN;
    else if (randomNumber < 65)
        p.type = HEALTH;
    else if (randomNumber < 85)
        p.type = AMMO;
    else
        p.type = TEMP_BUFF;

    p.texture = pickupTextures[p.type];

    pickups.push_back(p);
    
}

void updatePickups(
    float playerX,
    float playerY,
    float dt,
    PlayerPickupStats& player
)
{
    if (player.buffTimer > 0)
    {
        player.buffTimer -= dt;

        if (player.buffTimer < 0)
            player.buffTimer = 0;
    }

    for (int i = 0; i < (int)pickups.size(); i++)
    {
        Pickup& p = pickups[i];

        if (!p.active)
            continue;

        float dx = playerX - p.x;
        float dy = playerY - p.y;

        float distance = sqrt(dx * dx + dy * dy);

        if (distance < 22)
        {
            p.active = false;

            switch (p.type)
            {
            case COIN:
                player.coins += 1;
                break;

            case HEALTH:
                player.health += 25;

                if (player.health > player.maxHealth)
                    player.health = player.maxHealth;
                break;

            case AMMO:
                player.ammo += 10;
                break;

            case TEMP_BUFF:
                player.buffTimer = 5;
                break;
            }
        }
    }
}

void drawPickups()
{
    for (int i = 0; i < (int)pickups.size(); i++)
    {
        Pickup& p = pickups[i];

        if (!p.active)
            continue;
        cout << "Drawing pickup at: " << p.x << ", " << p.y << endl;
        if (p.texture != 0)
        {
            drawTexture(
                p.texture,
                p.x - 20,
                p.y - 20,
                40,
                40
            );
        }
        

    }

   // glColor3f(1, 1, 1);
}

void clearPickups()
{
    pickups.clear();
}
