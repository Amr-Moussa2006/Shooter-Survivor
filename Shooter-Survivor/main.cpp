#include <windows.h>
#include <GL/glut.h>
#include <mmsystem.h>
#include <cstdlib>

#include "menu.h"
#include "world.h"
#include "texture.h"
#include "playerctl.h"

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
        //
    }
    else if (currentState == PLAYING)
    {
        drawWorld();
        drawPlayer();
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
    glViewport(0, 0, w, h);
}

void update(int value)
{
    if (currentState == PLAYING)
    {
        updateWorld();
        updatePlayer();
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

void playClickSound()
{
    PlaySound(TEXT("Sounds/hover.wav"), NULL, SND_FILENAME | SND_ASYNC);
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
            currentState = PLAYING;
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

    glutPostRedisplay();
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
    initWorld();
    initPlayer(WIDTH, HEIGHT);

    PlaySound(TEXT("Sounds/hover.wav"), NULL, SND_FILENAME | SND_ASYNC);

    PlaySound(NULL, NULL, 0);

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutMouseFunc(mouse);

    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(playerKeyUp);
    glutMotionFunc(playerMouseMove);
    glutPassiveMotionFunc(playerMouseMove);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
