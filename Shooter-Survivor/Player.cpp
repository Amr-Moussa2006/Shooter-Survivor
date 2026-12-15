#include "Player.h"
#include <cmath>
#include <algorithm>
#include <vector>
using namespace std;

void Player::tickInvuln(float dt) { invuln -= dt; }

static bool circlesOverlap(float ax, float ay, float ar, float bx, float by, float br) {
	float dx = ax - bx, dy = ay - by, r = ar + br;
	return dx * dx + dy * dy <= r * r;
}

bool Player::touches(float ox, float oy, float or_) const    { return circlesOverlap(x, y, radius, ox, oy, or_); }
bool Player::canPickUp(float ox, float oy, float or_) const  { return circlesOverlap(x, y, pickupRadius, ox, oy, or_); }

bool Player::takeHit() {
	if (invuln > 0) return false;
	hp -= contactDamage;
	invuln = hitInvuln;
	return true;
}

void Player::heal(int amount) { hp = min(hp + amount, maxHp); }
void Player::healPickup()     { heal(max(1, maxHp * healPercent / 100)); }

void Player::addAmmo(int rounds) { reserveAmmo = min(reserveAmmo + rounds, maxReserveAmmo); }
void Player::ammoPickup()        { addAmmo(ammoPerDrop); }

void Player::addCoins(int n) { coins += n; }
void Player::coinPickup()    { addCoins(coinsPerPickup); }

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
		if (reloadLeft <= 0) {
			int take = min(maxAmmo - ammo, reserveAmmo);   // only load what we actually have spare
			ammo += take;
			reserveAmmo -= take;
		}
		return;
	}
	if (reserveAmmo > 0 && (ammo <= 0 || (in.reload && ammo < maxAmmo))) {
		reloadLeft = reloadTime;
		return;
	}
	if (ammo <= 0) return;     // completely out - wait for an ammo drop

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