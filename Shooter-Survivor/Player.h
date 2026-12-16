#pragma once
#include <vector>
#include "Bullet.h"
using namespace std;

struct PlayerInput {
	bool up = false, down = false, left = false, right = false;
	bool fire = false, reload = false;
	float aimX = 0, aimY = 0;


	vector<float> targets;   // angles to enemies in range
};

struct Player {
	// Base values. collision.h/.cpp read these directly, so the two files can never disagree.
	static constexpr float BODY_RADIUS   = 30;     // body hitbox
	static constexpr float PICKUP_RADIUS = 70;     // how close a drop must be to be collected
	static constexpr float DROP_RADIUS   = 16;     // size of a drop lying on the ground
	static constexpr int   BASE_DAMAGE   = 10;     // damage per bullet

	float x = 0, y = 0, angle = 0;
	float radius = BODY_RADIUS;            // body hitbox (what enemies touch)
	float pickupRadius = PICKUP_RADIUS;    // how close a drop must be to be collected
	int maxHp = 100;            // max health - the shop can raise this later
	int hp = maxHp;             // current health, starts full
	float invuln = 0;           // seconds of damage immunity left after a hit
	int coins = 99999999;

	float speed = 320;
	float fireDelay = 0.2f;
	float reloadTime = 1.2f;
	int maxAmmo = 12;
	int multishot = 1;
	int damage = BASE_DAMAGE;
	int pierce = 0;
	int bounces = 0;

	int ammo = 12;               // rounds in the magazine
	int reserveAmmo = 36;        // spare rounds; reloading pulls from here, ammo drops add to it
	int maxReserveAmmo = 120;    // cap on spare rounds (shop can raise this later)
	float cooldown = 0, reloadLeft = 0;


	// Rules for what happens TO the player. collision.cpp only detects overlaps and calls these.
	int ammoPerDrop = 4;          // spare rounds one ammo drop gives
	int coinsPerPickup = 1;       // coins one coin drop gives
	int ammoDropChance = 100;     // % chance a kill drops ammo   (a shop "luck" upgrade could raise these)
	int coinDropChance = 50;      // % chance a kill drops a coin
	int healthDropChance = 20;    // % chance a kill drops health
	int healPercent = 10;         // % of maxHp one health pickup restores
	int contactDamage = 10;       // damage taken when an enemy touches us
	float hitInvuln = 0.5f;       // seconds of immunity after a hit

	void update(const PlayerInput& in, float dt, vector<Bullet>& bullets);
	void tickInvuln(float dt);     // call once per frame
	bool touches(float ox, float oy, float or_) const;      // does something at (ox,oy) overlap our body (radius)?
	bool canPickUp(float ox, float oy, float or_) const;    // is something at (ox,oy) inside our pickupRadius?
	bool takeHit();                // enemy contact: returns true if damage was applied
	void heal(int amount);         // clamped to maxHp
	void healPickup();             // heals healPercent% of maxHp (min 1)
	void addAmmo(int rounds);      // adds to reserve, clamped to maxReserveAmmo
	void ammoPickup();             // adds ammoPerDrop
	void addCoins(int n);
	void coinPickup();             // adds coinsPerPickup
};
