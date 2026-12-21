#ifndef ROBOTIC_ARM_H
#define ROBOTIC_ARM_H

#include "GraphicsUtils.h"

class RoboticArm
{
private:
    float baseAngle;     // زاوية دوران القاعدة حول المحور العمودي Y.
    float shoulderAngle; // زاوية ميلان الكتف (الذراع السفلية) حول محور Z.
    float elbowAngle;    // زاوية انحناء المرفق (الذراع العلوية) حول محور Z.
    float gripOffset;    // مسافة كل إصبع من إصبعي الملقط عن المنتصف (كلما كبرت يُفتح الملقط، وكلما صغرت يُغلق).

public:
    RoboticArm() { reset(); }

    void reset()
    {
        baseAngle = 0.0f;
        shoulderAngle = 20.0f;
        elbowAngle = -45.0f;
        gripOffset = 0.14f;
    }

    void updateAuto(float beltTime)
    {
        baseAngle = 55.0f * sinf(beltTime * 0.8f);
        shoulderAngle = 15.0f + 15.0f * sinf(beltTime * 1.4f);
        elbowAngle = -55.0f + 20.0f * cosf(beltTime * 1.4f);
        gripOffset = 0.10f + 0.06f * (0.5f + 0.5f * sinf(beltTime * 2.2f));
    }

    void rotateBase(float delta) { baseAngle += delta; }

    void moveShoulder(float delta)
    {
        float next = shoulderAngle + delta;
        if (next >= -45.0f && next <= 60.0f)
            shoulderAngle = next;
    }

    void moveElbow(float delta)
    {
        float next = elbowAngle + delta;
        if (next >= -110.0f && next <= 45.0f)
            elbowAngle = next;
    }

    void moveGrip(float delta)
    {
        float next = gripOffset + delta;
        if (next >= 0.06f && next <= 0.18f)
            gripOffset = next;
    }

    // التحريك التلقائي

    void draw(GLTexture &texMetal, bool isShadow = false) const
    {
        if (!isShadow)
        {
            setMetalMaterial();
            useTexture(texMetal);
        }

        glPushMatrix();
        glTranslatef(0.0f, 0.0f, -1.1f);

        if (!isShadow)
            glColor3f(0.35f, 0.38f, 0.42f);
        glPushMatrix();
        glTranslatef(0.0f, 0.12f, 0.0f);
        drawOctagonBase(0.75f, 0.24f); // القاعدة الثمانية الرمادية الثابتة
        glPopMatrix();

        glRotatef(baseAngle, 0.0f, 1.0f, 0.0f);
        if (!isShadow)
            glColor3f(0.95f, 0.55f, 0.10f);
        glPushMatrix();
        glTranslatef(0.0f, 0.38f, 0.0f);
        drawOctagonBase(0.50f, 0.28f); // القرص البرتقالي الدوّار
        glPopMatrix();

        glTranslatef(0.0f, 0.55f, 0.0f);
        glRotatef(shoulderAngle, 0.0f, 0.0f, 1.0f); // ميلان الكتف حول محور Z

        if (!isShadow)
            glColor3f(0.95f, 0.65f, 0.15f);
        glPushMatrix();
        glTranslatef(0.0f, 0.70f, 0.0f);
        drawBox(0.28f, 1.40f, 0.28f); // رسم الذراع السفلية
        glPopMatrix();

        glTranslatef(0.0f, 1.40f, 0.0f);         // الصعود إلى نهاية الذراع السفلية
        glRotatef(elbowAngle, 0.0f, 0.0f, 1.0f); // ثني المرفق حول Z

        if (!isShadow)
        {
            glDisable(GL_TEXTURE_2D);
            glColor3f(0.25f, 0.28f, 0.32f);
        }
        glutSolidSphere(0.18, 16, 16); // كرة المفصل الدائرية

        if (!isShadow)
        {
            glEnable(GL_TEXTURE_2D);
            glColor3f(0.85f, 0.88f, 0.92f);
        }
        glPushMatrix();
        glTranslatef(0.0f, 0.55f, 0.0f);
        drawBox(0.22f, 1.10f, 0.22f); // رسم الذراع العلوية
        glPopMatrix();

        glTranslatef(0.0f, 1.15f, 0.0f);
        if (!isShadow)
            glColor3f(0.25f, 0.28f, 0.32f);
        drawBox(0.18f, 0.12f, 0.44f);

        if (!isShadow)
            glColor3f(0.9f, 0.25f, 0.2f);
        glPushMatrix();
        glTranslatef(0.0f, 0.18f, gripOffset);
        drawBox(0.10f, 0.30f, 0.06f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0.0f, 0.18f, -gripOffset);
        drawBox(0.10f, 0.30f, 0.06f);
        glPopMatrix();

        glPopMatrix();
    }
};

#endif
