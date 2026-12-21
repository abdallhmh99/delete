#ifndef CAMERA_H
#define CAMERA_H
// حمابة تمنع تضمين ملف الكاميرا اكثر من مرة والاغلاق في اخر
#include "GraphicsUtils.h"

class Camera
{
private:
    float yaw, pitch, dist;
    int lastMouseX, lastMouseY;
    bool isDragging; // هل المستخدم يضغط حالياً بزر الماوس الأيسر ويسحب لتحريك الكاميرا
    // yaw زاوية الدوران الأفقية
    // pitch زاوية الدوران العامودية
public:
    Camera()
    {
        reset();
        lastMouseX = 0;
        lastMouseY = 0;
        isDragging = false;
    }

    void reset()
    {
        yaw = 35.0f;
        pitch = 28.0f;
        dist = 9.5f;
    }

    void apply() const // تقرا المتغيرات ولا تعدلها
    {
        float yawRad = yaw * PI / 180.0f;
        float pitchRad = pitch * PI / 180.0f;
        float eyeX = dist * cosf(pitchRad) * sinf(yawRad);
        float eyeY = dist * sinf(pitchRad);
        float eyeZ = dist * cosf(pitchRad) * cosf(yawRad);
        gluLookAt(eyeX, eyeY, eyeZ, 0.0, 0.9, 0.0, 0.0, 1.0, 0.0);
    }

    void rotate(float dYaw, float dPitch)
    {
        yaw += dYaw;
        pitch += dPitch;
        if (pitch > 80.0f)
            pitch = 80.0f;
        if (pitch < -5.0f)
            pitch = 8.0f;
    }

    void zoom(float delta)
    {
        float next = dist + delta;
        if (next >= 4.0f && next <= 18.0f)
            dist = next;
    }

    void onMouse(int button, int state, int x, int y)
    {
        if (button == GLUT_LEFT_BUTTON)
        {
            isDragging = (state == GLUT_DOWN);
            lastMouseX = x;
            lastMouseY = y;
        }
    }

    void onMotion(int x, int y)
    {
        if (isDragging)
        {
            rotate((x - lastMouseX) * 0.4f, (y - lastMouseY) * 0.3f);
            lastMouseX = x;
            lastMouseY = y;
            glutPostRedisplay();
        }
    }
};

#endif
