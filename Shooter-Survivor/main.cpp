#include <windows.h>
#include <GL/glut.h>
#include <mmsystem.h>
#include <cstdlib>

#include "menu.h"
#include "world.h"
#include "texture.h"
#include "playerctl.h"
#include "shop.h"
using namespace std;

#pragma comment(lib, "winmm.lib")   // PlaySound

enum GameState
{
    MENU,
    PLAYING,
    PAUSED,
    SHOP,
    GAMEOVER
};

GameState currentState = MENU;

int windowW = 1200;
int windowH = windowW * HEIGHT / WIDTH;
float roundTimer = 45.0f;
int currentRound = 1;

void playClickSound()
{
    PlaySound(TEXT("Sounds/hover.wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (currentState == MENU)
    {
        drawMenu();
    }
    else if (currentState == SHOP)
    {
        bool nextRound = handleShopClick(
            getPlayer().x, getPlayer().y,
            getPlayer().coins,
            getPlayer().maxAmmo, getPlayer().ammo,
            getPlayer().maxHp, getPlayer().hp,
            getPlayer().speed,
            getPlayer().pickupRadius,
            getPlayer().reloadTime,
			getPlayer().damage, getPlayer().pierce, getPlayer().bounces
        );

        if (nextRound) {
            playClickSound();
            currentRound++;
            roundTimer = 45.0f;
            currentState = PLAYING;
			getPlayer().hp = getPlayer().maxHp; // Restore health at the start of the next round
        }
    }
    else if (currentState == PLAYING)
    {
        drawWorld();
        drawPlayer();
    }
    else if (currentState == SHOP)
    {
        drawWorld();
        drawPlayer();
        drawShop(getPlayer().coins, currentRound); // Pass your player's coins variable
    }
    else if (currentState == PAUSED)
    {
        drawWorld();
        drawPlayer();
        drawPauseMenu();
    }
    else if (currentState == GAMEOVER)
    {
        drawWorld();
        drawPlayer();
        drawGameOver();
    }

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    // mouse coordinates are converted with the real window size
    windowW = w > 0 ? w : 1;
    windowH = h > 0 ? h : 1;
    glViewport(0, 0, w, h);
}

void update(int value)
{
    if (currentState == PLAYING)
    {
        updateWorld();
        updatePlayer();

        roundTimer -= 0.016f; // Matches your 16ms glutTimerFunc
        if (roundTimer <= 0.0f)
        {
            rollShopItems();
            currentState = SHOP;
        }
    }

        if (isPlayerDead())
            currentState = GAMEOVER;
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}


void mouse(int button, int state, int x, int y)
{
    playerMouseButton(button, state, x, y, currentState == PLAYING);

    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    x = x * WIDTH / windowW;
    y = HEIGHT - (y * HEIGHT / windowH);

    if (currentState == MENU)
    {
        int action = handleMenuClick(x, y);

        if (action == 1) {
            playClickSound();
            resetWorld();
            currentRound = 1;
            roundTimer = 45.0f;
            currentState = PLAYING;
        }
    }
    else if (currentState == SHOP)
    {
        bool nextRound = handleShopClick(
            getPlayer().x, getPlayer().y,
            getPlayer().coins,
            getPlayer().maxAmmo, getPlayer().ammo,
            getPlayer().maxHp, getPlayer().hp,
            getPlayer().speed,
            getPlayer().pickupRadius,
            getPlayer().reloadTime,
			getPlayer().damage, getPlayer().pierce, getPlayer().bounces
        );

        if (nextRound) {
            playClickSound();
            currentRound++;
            roundTimer = 45.0f;
            currentState = PLAYING;
			getPlayer().hp = getPlayer().maxHp; // Restore health at the start of the next round
        }
    }
    else if (currentState == PAUSED)
    {
        int action = handleMenuClick(x, y);

        if (action)
            playClickSound();

        if (action == 2)
            currentState = PLAYING;
        else if (action == 3)
            currentState = SHOP;
        else if (action == 4)
            currentState = MENU;
    }
    else if (currentState == GAMEOVER)
    {
        currentState = MENU;   // click anywhere to return to the menu
    }

    glutPostRedisplay();
}

// mouse moved (with or without a button held)
void mouseMove(int x, int y)
{
    playerMouseMove(x, y);
}

void keyboardUp(unsigned char key, int x, int y)
{
    playerKeyUp(key, x, y);
}

void keyboard(unsigned char key, int x, int y)
{
    playerKeyDown(key, x, y);

    if (key == 27)
    {
        if (currentState == PLAYING) {
            playClickSound();
            currentState = PAUSED;
        }
        else if (currentState == PAUSED) {
            playClickSound();
            currentState = PLAYING;
        }
        else if (currentState == SHOP) {
            playClickSound();
            currentState = PAUSED;   // back out of the shop
        }
    }
    glutPostRedisplay();
}

int main(int argc, char** argv)
{

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

    glutInitWindowSize(windowW, windowH);

    glutInitWindowPosition(
        (glutGet(GLUT_SCREEN_WIDTH) - windowW) / 2,
        (glutGet(GLUT_SCREEN_HEIGHT) - windowH) / 2
    );

    glutCreateWindow("Shooter Survivor");

    glClearColor(0, 0, 0, 1);

    glEnable(GL_TEXTURE_2D);

    initMenu();
    initPlayer(WIDTH, HEIGHT);   // before initWorld: resetWorld() resets the player
    initShop();
    initWorld();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutMouseFunc(mouse);

    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);

    glutPassiveMotionFunc(mouseMove);   // mouse moving, no button held
    glutMotionFunc(mouseMove);          // mouse moving, button held

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
