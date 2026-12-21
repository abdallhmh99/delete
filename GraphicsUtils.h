#ifndef GRAPHICS_UTILS_H
#define GRAPHICS_UTILS_H

#include <windows.h>
#include <GL/freeglut.h>
#include <cmath>
#include "gltexture.h"

const float PI = 3.14159265f;

inline void setMetalMaterial()
{
    GLfloat matMetalSpec[] = {0.85f, 0.85f, 0.9f, 1.0f};
    GLfloat matNoEmit[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matMetalSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 80.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, matNoEmit);
}

inline void setMatteMaterial()
{
    GLfloat matMatteSpec[] = {0.1f, 0.1f, 0.1f, 1.0f};
    GLfloat matNoEmit[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, matMatteSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 8.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, matNoEmit);
}

inline void useTexture(GLTexture &t)
{
    glEnable(GL_TEXTURE_2D);
    t.Use();
}

inline void drawBox(float w, float h, float d, float repU = 1.0f, float repV = 1.0f)
{
    float x = w * 0.5f, y = h * 0.5f, z = d * 0.5f;
    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0);
    glVertex3f(-x, -y, z);
    glTexCoord2f(repU, 0);
    glVertex3f(x, -y, z);
    glTexCoord2f(repU, repV);
    glVertex3f(x, y, z);
    glTexCoord2f(0, repV);
    glVertex3f(-x, y, z);

    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0);
    glVertex3f(x, -y, -z);
    glTexCoord2f(repU, 0);
    glVertex3f(-x, -y, -z);
    glTexCoord2f(repU, repV);
    glVertex3f(-x, y, -z);
    glTexCoord2f(0, repV);
    glVertex3f(x, y, -z);

    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0);
    glVertex3f(-x, y, z);
    glTexCoord2f(repU, 0);
    glVertex3f(x, y, z);
    glTexCoord2f(repU, repV);
    glVertex3f(x, y, -z);
    glTexCoord2f(0, repV);
    glVertex3f(-x, y, -z);

    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0);
    glVertex3f(-x, -y, -z);
    glTexCoord2f(repU, 0);
    glVertex3f(x, -y, -z);
    glTexCoord2f(repU, repV);
    glVertex3f(x, -y, z);
    glTexCoord2f(0, repV);
    glVertex3f(-x, -y, z);

    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0);
    glVertex3f(x, -y, z);
    glTexCoord2f(repU, 0);
    glVertex3f(x, -y, -z);
    glTexCoord2f(repU, repV);
    glVertex3f(x, y, -z);
    glTexCoord2f(0, repV);
    glVertex3f(x, y, z);

    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0);
    glVertex3f(-x, -y, -z);
    glTexCoord2f(repU, 0);
    glVertex3f(-x, -y, z);
    glTexCoord2f(repU, repV);
    glVertex3f(-x, y, z);
    glTexCoord2f(0, repV);
    glVertex3f(-x, y, -z);

    glEnd();
}

inline void drawOctagonBase(float radius, float height)
{
    float halfH = height * 0.5f;
    glBegin(GL_POLYGON);
    glNormal3f(0, 1, 0);
    for (int i = 0; i < 8; i++)
    {
        float a = i * (2.0f * PI / 8.0f);
        glTexCoord2f(0.5f + 0.5f * cosf(a), 0.5f + 0.5f * sinf(a));
        glVertex3f(radius * cosf(a), halfH, radius * sinf(a));
    }
    glEnd();

    glBegin(GL_QUADS);
    for (int i = 0; i < 8; i++)
    {
        float a1 = i * (2.0f * PI / 8.0f);
        float a2 = (i + 1) * (2.0f * PI / 8.0f);
        float nx = cosf((a1 + a2) * 0.5f);
        float nz = sinf((a1 + a2) * 0.5f);
        glNormal3f(nx, 0.0f, nz);
        glTexCoord2f(0, 0);
        glVertex3f(radius * cosf(a1), -halfH, radius * sinf(a1));
        glTexCoord2f(1, 0);
        glVertex3f(radius * cosf(a2), -halfH, radius * sinf(a2));
        glTexCoord2f(1, 1);
        glVertex3f(radius * cosf(a2), halfH, radius * sinf(a2));
        glTexCoord2f(0, 1);
        glVertex3f(radius * cosf(a1), halfH, radius * sinf(a1));
    }
    glEnd();
}

inline void makeShadowMatrix(float m[16], const float plane[4], const float light[4])
{
    float dot = plane[0] * light[0] + plane[1] * light[1] + plane[2] * light[2] + plane[3] * light[3];
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            m[j * 4 + i] = -light[i] * plane[j];
            if (i == j)
                m[j * 4 + i] += dot;
        }
    }
}

inline void drawAxes(float len = 3.0f)
{
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    // رسم المحاور الثلاثة
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    // محور X (أحمر)
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(len, 0.02f, 0.0f);

    // محور Y (أخضر)
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(0.0f, len, 0.0f);

    // محور Z (أزرق)
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glVertex3f(0.0f, 0.02f, len);
    glEnd();

    // رسم نقطة الأصل (0, 0, 0) باللون الأصفر
    glPointSize(10.0f);
    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3f(0.0f, 0.02f, 0.0f);
    glEnd();

    glLineWidth(1.0f);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

#endif
