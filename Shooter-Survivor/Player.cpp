#include "Player.h"
#include <cmath>
#include <vector>

void Player::update(const PlayerInput& in, float dt, vector<Bullet>& bullets) {
	float dx = float(in.right) - float(in.left);
	float dy = float(in.up) - float(in.down);
	float len = sqrt(dx * dx + dy * dy);
	if (len > 0) {
		x += dx / len * speed * dt;
		y += dy / len * speed * dt;
	}

	angle = atan2(in.aimY - y, in.aimX - x);
	if (cooldown > 0) cooldown -= dt;

	if (reloadLeft > 0) {
		reloadLeft -= dt;
		if (reloadLeft <= 0) ammo = maxAmmo;
		return;
	}
	if ((in.reload && ammo < maxAmmo) || ammo <= 0) {
		reloadLeft = reloadTime;
		return;
	}

	if (in.fire && cooldown <= 0) {
		if (in.targets.empty()) {
			spawnBullet(bullets, x, y, angle, damage, pierce, bounces);        // toward the mouse
		}
		else {
			for (float a : in.targets)
				spawnBullet(bullets, x, y, a, damage, pierce, bounces);        // one per enemy
		}
		ammo--;                // one ammo per volley
		cooldown = fireDelay;
	}

}