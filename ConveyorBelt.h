#ifndef CONVEYOR_BELT_H
#define CONVEYOR_BELT_H
// حماية منع تضمين الملف اكثر  من مرة
#include "GraphicsUtils.h"

class ConveyorBelt
{
private:
    float boxPos[3];
    // احداثيات x لكل صندوق

public:
    ConveyorBelt()
    {
        boxPos[0] = -3.0f;
        boxPos[1] = -0.5f;
        boxPos[2] = 2.0f;
    }

    // دالة تحديث الحركة
    void update(float dt, float speedFactor)
    {
        for (int i = 0; i < 3; i++)
        {
            boxPos[i] -= 0.6f * dt * speedFactor;
            if (boxPos[i] < -4.0f)
                boxPos[i] = 4.0f;
        }
        // dt 234–238
    }

    void draw(GLTexture &texMetal, GLTexture &texBelt, GLTexture &texBox, bool isRunning) const
    {
        setMatteMaterial(); // ضبط مادة مطفأة (غير لامعة) لأجزاء السير

        glPushMatrix();
        glTranslatef(0.0f, 0.35f, 1.2f); // ينقل نقطة الأصل إلى مركز جسم السير
        glColor3f(0.45f, 0.48f, 0.55f);
        useTexture(texMetal);
        drawBox(8.2f, 0.25f, 1.3f, 4.0f, 1.0f);

        // الأرجل الثمانية
        for (float lx = -3.6f; lx <= 3.6f; lx += 2.4f)
        {
            for (float lz = -0.5f; lz <= 0.5f; lz += 1.0f)
            {
                glPushMatrix();
                glTranslatef(lx, -0.22f, lz);
                glScalef(0.15f, 0.35f, 0.15f);
                drawBox(1.0f, 1.0f, 1.0f);
                glPopMatrix();
            }
        }

        // شريط الحزام الاسود
        glPushMatrix();
        glTranslatef(0.0f, 0.14f, 0.0f);
        glColor3f(1.0f, 1.0f, 1.0f);
        useTexture(texBelt);
        drawBox(8.0f, 0.04f, 1.1f, 8.0f, 1.0f);
        glPopMatrix();

        glDisable(GL_TEXTURE_2D); // يعطّل الخامات ليرسم بلون أصفر صافي
        // رسم المثلثات الصفراء
        glColor3f(1.0f, 0.8f, 0.1f);
        for (float ax = -3.0f; ax <= 3.0f; ax += 1.5f)
        {
            glBegin(GL_TRIANGLES);
            glNormal3f(0, 0, 1);
            glVertex3f(ax - 0.12f, -0.06f, 0.67f);
            glVertex3f(ax - 0.12f, 0.06f, 0.67f);
            glVertex3f(ax + 0.12f, 0.00f, 0.67f);
            glEnd();
        }

        // رسم 6 نقاط اضاءة
        glDisable(GL_LIGHTING);
        glPointSize(6.0f);
        glBegin(GL_POINTS);
        for (float px = -3.5f; px <= 3.5f; px += 1.4f)
        {
            if (isRunning)
                glColor3f(0.1f, 1.0f, 0.3f);
            else
                glColor3f(1.0f, 0.2f, 0.2f);
            glVertex3f(px, 0.16f, 0.58f);
        }
        glEnd();
        glEnable(GL_LIGHTING);
        glPopMatrix();

        // رسم ال 3 صناديق
        useTexture(texBox);
        glColor3f(1.0f, 1.0f, 1.0f);
        for (int i = 0; i < 3; i++)
        {
            glPushMatrix();
            glTranslatef(boxPos[i], 0.76f, 1.2f);
            drawBox(0.55f, 0.55f, 0.55f);
            glPopMatrix();
        }
    }

    void drawShadows(const float floorShadowMat[16], const float beltShadowMat[16]) const
    {
        glPushMatrix();
        glMultMatrixf(floorShadowMat);   // ضرب المصفوفة الحالية بمصفوفة ظل الأرضية.
        glTranslatef(0.0f, 0.35f, 1.2f); // نقل الصندوق إلى نفس موقع جسم السير في المشهد.
        drawBox(8.2f, 0.25f, 1.3f);
        glPopMatrix();

        for (int i = 0; i < 3; i++)
        {
            glPushMatrix();
            glMultMatrixf(beltShadowMat);
            glTranslatef(boxPos[i], 0.76f, 1.2f);
            drawBox(0.55f, 0.55f, 0.55f);
            glPopMatrix();
        }
    }
};

#endif
