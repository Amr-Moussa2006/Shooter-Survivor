#pragma once
#include <vector>
using namespace std;


struct Bullet {
	float x, y;
	float sx, sy;
	float life;
	float radius;
	int damage;
	bool alive;

	int pierceLeft;   // extra enemies it can pass through
	int bounces;      // wall bounces left (ricochet)
	int lastHitId;    // last enemy hit, stops one enemy being hit every frame
};

void spawnBullet(vector<Bullet>& bullets, float x, float y, float angle, int damage, int pierce = 0, int bounces = 0);

void updateBullets(vector<Bullet>& bullets, float dt);

void setBulletWorld(int w, int h);
bool bulletHit(Bullet& b, int enemyId);