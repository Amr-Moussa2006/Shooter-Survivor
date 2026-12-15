
#include <windows.h>
#include <GL/glut.h>
#include <cstdio>
#include "texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
using namespace std;

unsigned int loadTexture(const char* path)
{
    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);

    unsigned char* data =
        stbi_load(path, &width, &height, &channels, 0);

    if (!data)
        return 0;

    unsigned int texture;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    GLenum format = channels == 4 ? GL_RGBA : GL_RGB;

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    stbi_image_free(data);

    return texture;
}

void drawTexture(
    unsigned int texture,
    float x, float y,
    float width, float height
)
{
    if (texture == 0)
        return;

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBindTexture(GL_TEXTURE_2D, texture);

    glColor4f(1, 1, 1, 1);

    glBegin(GL_QUADS);

    glTexCoord2f(0, 0);
    glVertex2f(x, y);

    glTexCoord2f(1, 0);
    glVertex2f(x + width, y);

    glTexCoord2f(1, 1);
    glVertex2f(x + width, y + height);

    glTexCoord2f(0, 1);
    glVertex2f(x, y + height);

    glEnd();

    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

ButtonImage loadButtonImage(const char* path)
{
    ButtonImage img{ nullptr, 0, 0 };

    int channels;

    stbi_set_flip_vertically_on_load(true);   // same orientation as loadTexture (y-up)

    img.pixels = stbi_load(
        path,
        &img.width,
        &img.height,
        &channels,
        4
    );

    if (!img.pixels)
    {
        img.width = 0;
        img.height = 0;
    }

    return img;
}
