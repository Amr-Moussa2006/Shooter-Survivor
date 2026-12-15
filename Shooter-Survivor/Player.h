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
	float x = 0, y = 0, angle = 0;
	float radius = 30;          // body hitbox (what enemies touch)
	float pickupRadius = 70;    // how close a drop must be to be collected
	int hp = 100, maxHp = 100;
	float invuln = 0;           // seconds of damage immunity left after a hit
	int xp = 0, coins = 0;

	float speed = 320;
	float fireDelay = 0.2f;
	float reloadTime = 1.2f;
	int maxAmmo = 12;
	int multishot = 1;
	int damage = 10;
	int pierce = 0;
	int bounces = 0;

	int ammo = 12;
	float cooldown = 0, reloadLeft = 0;


	void update(const PlayerInput& in, float dt, vector<Bullet>& bullets);
};
