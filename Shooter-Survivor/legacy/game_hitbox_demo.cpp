#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

using namespace std;

struct Vec2 { float x, y; };
struct Player { Vec2 pos{ 0, 0 }; float radius = 0.05f, pickupRadius = 0.2f; int hp = 100; float invuln = 0; };
struct Enemy { Vec2 pos; float radius = 0.05f; int hp = 3; };
struct Bullet { Vec2 pos, vel; float radius = 0.01f; bool dead = false; };
enum class Drop { XP, Coin, Health };
struct Pickup { Vec2 pos; Drop type; float radius = 0.03f; bool taken = false; };

bool overlap(Vec2 a, float ra, Vec2 b, float rb) {
    float dx = a.x - b.x, dy = a.y - b.y, r = ra + rb;
    return dx * dx + dy * dy <= r * r;
}

bool sweptHit(Vec2 a, Vec2 b, float ra, Vec2 c, float rc) {
    float abx = b.x - a.x, aby = b.y - a.y;
    float len2 = abx * abx + aby * aby;
    float t = len2 > 0 ? ((c.x - a.x) * abx + (c.y - a.y) * aby) / len2 : 0;
    t = clamp(t, 0.0f, 1.0f);
    return overlap({ a.x + abx * t, a.y + aby * t }, ra, c, rc);
}

void drawCircle(Vec2 c, float r, GLenum mode = GL_LINE_LOOP) {
    glBegin(mode);
    for (int i = 0; i < 32; i++) {
        float a = i * 6.2831853f / 32;
        glVertex2f(c.x + cos(a) * r, c.y + sin(a) * r);
    }
    glEnd();
}

int main() {
    srand(time(nullptr));
    if (!glfwInit()) return 1;
    GLFWwindow* window = glfwCreateWindow(800, 800, "Hitbox demo", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    Player p;
    vector<Enemy> enemies;
    vector<Bullet> bullets;
    vector<Pickup> pickups;

    float spawnTimer = 2.0f;

    int xp = 0, coins = 0;

    auto reset = [&] {
        xp = coins = 0;
        pickups.clear();
        spawnTimer = 2.0f;
        p = Player{};
        bullets.clear();
        enemies = { { { -0.7f, 0.7f } },{ { 0.7f, 0.6f } },{ { 0.6f, -0.7f } } };
        };
    reset();

    double last = glfwGetTime();
    float cooldown = 0;

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = min(float(now - last), 0.05f);
        last = now;
        auto key = [&](int k) { return glfwGetKey(window, k) == GLFW_PRESS; };

        if (key(GLFW_KEY_R) || p.hp <= 0) reset();

        // WASD movement
        if (key(GLFW_KEY_A)) p.pos.x -= 0.6f * dt;
        if (key(GLFW_KEY_D)) p.pos.x += 0.6f * dt;
        if (key(GLFW_KEY_S)) p.pos.y -= 0.6f * dt;
        if (key(GLFW_KEY_W)) p.pos.y += 0.6f * dt;

        // Aim with the mouse, hold left button to shoot
        double mx, my;
        int w, h;
        glfwGetCursorPos(window, &mx, &my);
        glfwGetWindowSize(window, &w, &h);
        if (w == 0 || h == 0) { glfwWaitEvents(); continue; }
        float aspect = float(w) / h;
        Vec2 aim = { (float(mx) / w * 2 - 1) * aspect - p.pos.x,
                     1 - float(my) / h * 2 - p.pos.y };
        float len = hypot(aim.x, aim.y);

        cooldown -= dt;
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS
            && cooldown <= 0 && len > 0) {
            bullets.push_back({ p.pos,{ aim.x / len * 2, aim.y / len * 2 } });
            cooldown = 0.15f;
        }

        // Spawn an enemy every 2 seconds, up to 15 alive
        spawnTimer -= dt;
        if (spawnTimer <= 0) {
            spawnTimer = 2.0f;
            if (enemies.size() < 15) {
                // Random direction, far enough out to be off screen
                float angle = rand() / float(RAND_MAX) * 6.2831853f;
                float dist = hypot(aspect, 1.0f) + 0.1f;
                enemies.push_back({ { cos(angle) * dist, sin(angle) * dist } });
            }
        }

        // Enemies chase the player
        for (Enemy& e : enemies) {
            float dx = p.pos.x - e.pos.x, dy = p.pos.y - e.pos.y;
            float d = hypot(dx, dy);
            if (d > 0.001f) { e.pos.x += dx / d * 0.15f * dt; e.pos.y += dy / d * 0.15f * dt; }
        }

        // Collisions
        p.invuln -= dt;
        for (const Enemy& e : enemies)
            if (p.invuln <= 0 && overlap(p.pos, p.radius, e.pos, e.radius)) {
                p.hp -= 10;
                p.invuln = 1.0f;
            }

        for (Bullet& b : bullets) {
            Vec2 next = { b.pos.x + b.vel.x * dt, b.pos.y + b.vel.y * dt };
            for (Enemy& e : enemies)
                if (e.hp > 0 && sweptHit(b.pos, next, b.radius, e.pos, e.radius)) {
                    e.hp--;
                    b.dead = true;
                    if (e.hp == 0) {   // runs once, when the enemy dies
                        pickups.push_back({ e.pos, Drop::XP });
                        if (rand() % 100 < 50)
                            pickups.push_back({ { e.pos.x + 0.07f, e.pos.y }, Drop::Coin });
                        if (rand() % 100 < 20)
                            pickups.push_back({ { e.pos.x - 0.07f, e.pos.y }, Drop::Health });
                    }
                    break;
                }
            b.pos = next;
            if (fabs(b.pos.x) > 3 || fabs(b.pos.y) > 3) b.dead = true;
        }

        for (Pickup& k : pickups)
            if (overlap(p.pos, p.pickupRadius, k.pos, k.radius)) {
                k.taken = true;
                if (k.type == Drop::XP)   xp += 10;
                if (k.type == Drop::Coin) coins += 1;
                if (k.type == Drop::Health) p.hp = min(p.hp + 10, 100);
            }

        auto prune = [](auto& v, auto pred) {
            v.erase(remove_if(v.begin(), v.end(), pred), v.end());
            };
        prune(enemies, [](const Enemy& e) { return e.hp <= 0; });
        prune(bullets, [](const Bullet& b) { return b.dead; });
        prune(pickups, [](const Pickup& k) { return k.taken; });

        // Drawing
        int fw, fh;
        glfwGetFramebufferSize(window, &fw, &fh);
        glViewport(0, 0, fw, fh);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(-aspect, aspect, -1, 1, -1, 1);
        glClear(GL_COLOR_BUFFER_BIT);

        // Player: green (red while invulnerable); pickup range: blue
        if (p.invuln > 0) glColor3f(1, 0.3f, 0.3f); else glColor3f(0.2f, 1, 0.2f);
        drawCircle(p.pos, p.radius);
        glColor3f(0.3f, 0.5f, 1);
        drawCircle(p.pos, p.pickupRadius);

        glColor3f(1, 0.2f, 0.2f);
        for (const Enemy& e : enemies) drawCircle(e.pos, e.radius);
        glColor3f(1, 1, 0);
        for (const Bullet& b : bullets) drawCircle(b.pos, b.radius, GL_POLYGON);
        for (const Pickup& k : pickups) {
            if (k.type == Drop::XP)          glColor3f(0.8f, 0.3f, 1);   // purple
            else if (k.type == Drop::Coin)   glColor3f(1, 0.6f, 0);      // orange
            else                             glColor3f(0, 1, 1);         // cyan
            drawCircle(k.pos, k.radius);
        }

        // Health bar
        glColor3f(0.2f, 1, 0.2f);
        glRectf(-aspect + 0.05f, 0.9f, -aspect + 0.05f + p.hp * 0.005f, 0.95f);

        string title = "XP: " + to_string(xp) + "   Coins: " + to_string(coins);
        glfwSetWindowTitle(window, title.c_str());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
}