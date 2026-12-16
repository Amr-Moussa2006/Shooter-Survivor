
#include <GL/glut.h>
#include "menu.h"
#include "world.h"
#include "texture.h"
using namespace std;

unsigned int menuBackgroundTexture;
unsigned int logoTexture;
unsigned int startTexture;

unsigned int pausedTexture;
unsigned int resumeTexture;
unsigned int shopTexture;
unsigned int exitTexture;

unsigned int gameOverTexture;

ButtonImage startButtonImage;
ButtonImage resumeButtonImage;
ButtonImage shopButtonImage;
ButtonImage exitButtonImage;

const float LOGO_W = 720;
const float LOGO_H = 540;
const float LOGO_X = (WIDTH - LOGO_W) / 2;
const float LOGO_Y = HEIGHT - LOGO_H - 30;

const float START_W = 543;
const float START_H = 181;
const float START_X = WIDTH - START_W - 20;
const float START_Y = 20;

const float PAUSED_W = 790;
const float PAUSED_H = 444;
const float PAUSED_X = (WIDTH - PAUSED_W) / 2;
const float PAUSED_Y = HEIGHT - PAUSED_H - 50;

const float RESUME_W = 458;
const float RESUME_H = 257;
const float RESUME_X = (WIDTH - RESUME_W) / 2;
const float RESUME_Y = HEIGHT - RESUME_H - 350;

const float SHOP_W = 458;
const float SHOP_H = 257;
const float SHOP_X = (WIDTH - SHOP_W) / 2;
const float SHOP_Y = HEIGHT - SHOP_H - 450;

const float EXIT_W = 458;
const float EXIT_H = 257;
const float EXIT_X = (WIDTH - EXIT_W) / 2;
const float EXIT_Y = HEIGHT - EXIT_H - 550;

const float GAMEOVER_W = 896;
const float GAMEOVER_H = 504;
const float GAMEOVER_X = (WIDTH - GAMEOVER_W) / 2;
const float GAMEOVER_Y = (HEIGHT - GAMEOVER_H) / 2;


static bool inside(
    int x, int y,
    float bx, float by,
    float bw, float bh,
    ButtonImage& img
)
{
    if (!img.pixels)
        return false;

    if (x < bx || x > bx + bw ||
        y < by || y > by + bh)
        return false;

    float u = (x - bx) / bw;
    float v = (y - by) / bh;

    int px = (int)(u * img.width);
    int py = (int)(v * img.height);

    if (px < 0 || px >= img.width ||
        py < 0 || py >= img.height)
        return false;

    int index = (py * img.width + px) * 4;

    unsigned char alpha = img.pixels[index + 3];

    return alpha > 10;
}


void initMenu()
{
    menuBackgroundTexture = loadTexture("Images/StartingBackground.png");
    logoTexture = loadTexture("Images/Logo.png");
    startTexture = loadTexture("Images/StartButton.png");

    pausedTexture = loadTexture("Images/Paused.png");
    resumeTexture = loadTexture("Images/ResumeButton.png");
    shopTexture = loadTexture("Images/ShopButton.png");
    exitTexture = loadTexture("Images/ExitButton.png");

    startButtonImage = loadButtonImage("Images/StartButton.png");

    resumeButtonImage = loadButtonImage("Images/ResumeButton.png");
    shopButtonImage = loadButtonImage("Images/ShopButton.png");
    exitButtonImage = loadButtonImage("Images/ExitButton.png");

    gameOverTexture = loadTexture("Images/GameOver.png");
}


void drawMenu()
{
    drawTexture(menuBackgroundTexture, 0, 0, WIDTH, HEIGHT);

    drawTexture(logoTexture, LOGO_X, LOGO_Y, LOGO_W, LOGO_H);

    drawTexture(startTexture, START_X, START_Y, START_W, START_H);
}


int handleMenuClick(int x, int y)
{
    if (inside(x, y, START_X, START_Y, START_W, START_H, startButtonImage))
        return 1;
    else if (inside(x, y, RESUME_X, RESUME_Y, RESUME_W, RESUME_H, resumeButtonImage))
        return 2;
    else if (inside(x, y, SHOP_X, SHOP_Y, SHOP_W, SHOP_H, shopButtonImage))
        return 3;
    else if (inside(x, y, EXIT_X, EXIT_Y, EXIT_W, EXIT_H, exitButtonImage))
        return 4;

    return 0;
}

void drawOverlay()
{
    glDisable(GL_TEXTURE_2D);   // otherwise the last bound texture tints the overlay
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.6f);

    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WIDTH, 0);
    glVertex2f(WIDTH, HEIGHT);
    glVertex2f(0, HEIGHT);
    glEnd();

    glDisable(GL_BLEND);
}

void drawPauseMenu()
{
    drawOverlay();

    drawTexture(pausedTexture, PAUSED_X, PAUSED_Y, PAUSED_W, PAUSED_H);

    drawTexture(resumeTexture, RESUME_X, RESUME_Y, RESUME_W, RESUME_H);

    drawTexture(shopTexture, SHOP_X, SHOP_Y, SHOP_W, SHOP_H);

    drawTexture(exitTexture, EXIT_X, EXIT_Y, EXIT_W, EXIT_H);
}

void drawGameOver()
{
    drawOverlay();

    drawTexture(gameOverTexture, GAMEOVER_X, GAMEOVER_Y, GAMEOVER_W, GAMEOVER_H);
}
//
//void drawShop()
//{
//    drawOverlay();
//
//    const char* lines[] = { "SHOP", "Coming soon", "Press ESC to go back" };
//    float ys[] = { HEIGHT / 2.0f + 40, HEIGHT / 2.0f, HEIGHT / 2.0f - 40 };
//
//    glDisable(GL_TEXTURE_2D);
//    glColor3f(1, 1, 1);
//    for (int i = 0; i < 3; i++)
//    {
//        int w = 0;
//        for (const char* c = lines[i]; *c; c++)
//            w += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, *c);
//
//        glRasterPos2f((WIDTH - w) / 2.0f, ys[i]);
//        for (const char* c = lines[i]; *c; c++)
//            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
//    }
//}
