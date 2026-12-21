#ifndef FACTORY_SCENE_H
#define FACTORY_SCENE_H

#include "GraphicsUtils.h"
#include "OBJModel.h"
#include "RoboticArm.h"
#include "ConveyorBelt.h"
#include "Camera.h"

class FactoryScene
{
private:
    Camera cam;
    RoboticArm arm;
    ConveyorBelt conveyor;
    OBJModel barrel;

    GLTexture texFloor, texBelt, texBox, texMetal;

    bool isRunning, autoMode, ceilingLightOn, fogOn;
    float beltTime, speedFactor;
    int lastTime;

    GLfloat ceilingPos[4] = {0.0f, 6.0f, 0.0f, 1.0f};
    GLfloat statusPos[4] = {-2.2f, 2.3f, -1.6f, 1.0f};
    GLfloat greenDiff[4] = {0.1f, 0.9f, 0.2f, 1.0f};
    GLfloat redDiff[4] = {0.95f, 0.1f, 0.1f, 1.0f};

    void drawFloorAndGrid()
    {
        setMatteMaterial();
        glColor3f(1.0f, 1.0f, 1.0f);
        useTexture(texFloor);

        glBegin(GL_QUADS);
        glNormal3f(0, 1, 0);
        glTexCoord2f(0, 0);
        glVertex3f(-6.0f, 0.0f, 5.0f);
        glTexCoord2f(6, 0);
        glVertex3f(6.0f, 0.0f, 5.0f);
        glTexCoord2f(6, 5);
        glVertex3f(6.0f, 0.0f, -5.0f);
        glTexCoord2f(0, 5);
        glVertex3f(-6.0f, 0.0f, -5.0f);
        glEnd();

        glDisable(GL_TEXTURE_2D);
        glDisable(GL_LIGHTING);
        glLineWidth(2.0f);
        glColor3f(0.95f, 0.75f, 0.1f);
        glBegin(GL_LINES);
        glVertex3f(-1.6f, 0.01f, -2.5f);
        glVertex3f(1.6f, 0.01f, -2.5f);
        glVertex3f(1.6f, 0.01f, -2.5f);
        glVertex3f(1.6f, 0.01f, 0.2f);
        glVertex3f(1.6f, 0.01f, 0.2f);
        glVertex3f(-1.6f, 0.01f, 0.2f);
        glVertex3f(-1.6f, 0.01f, 0.2f);
        glVertex3f(-1.6f, 0.01f, -2.5f);
        glEnd();
        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
    }

    void drawStatusLamp()
    {
        GLfloat matNoEmit[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glPushMatrix();
        glTranslatef(-2.2f, 0.0f, -1.6f);

        setMetalMaterial();
        glColor3f(0.4f, 0.42f, 0.46f);
        useTexture(texMetal);
        glPushMatrix();
        glTranslatef(0.0f, 1.1f, 0.0f);
        drawBox(0.12f, 2.2f, 0.12f);
        glPopMatrix();

        glDisable(GL_TEXTURE_2D);
        glPushMatrix();
        glTranslatef(0.0f, 2.3f, 0.0f);
        if (isRunning)
        {
            GLfloat emitG[] = {0.1f, 0.9f, 0.2f, 1.0f};
            glMaterialfv(GL_FRONT, GL_EMISSION, emitG);
            glColor3f(0.2f, 1.0f, 0.3f);
        }
        else
        {
            GLfloat emitR[] = {0.95f, 0.1f, 0.1f, 1.0f};
            glMaterialfv(GL_FRONT, GL_EMISSION, emitR);
            glColor3f(1.0f, 0.15f, 0.15f);
        }
        glutSolidSphere(0.18, 16, 16);
        glMaterialfv(GL_FRONT, GL_EMISSION, matNoEmit);
        glPopMatrix();

        glColor3f(0.2f, 0.22f, 0.25f);
        glPushMatrix();
        glTranslatef(0.0f, 2.50f, 0.0f);
        glBegin(GL_TRIANGLES);
        glNormal3f(0, 0.5f, 1);
        glVertex3f(-0.22f, 0, 0.22f);
        glVertex3f(0.22f, 0, 0.22f);
        glVertex3f(0, 0.18f, 0);
        glNormal3f(1, 0.5f, 0);
        glVertex3f(0.22f, 0, 0.22f);
        glVertex3f(0.22f, 0, -0.22f);
        glVertex3f(0, 0.18f, 0);
        glNormal3f(0, 0.5f, -1);
        glVertex3f(0.22f, 0, -0.22f);
        glVertex3f(-0.22f, 0, -0.22f);
        glVertex3f(0, 0.18f, 0);
        glNormal3f(-1, 0.5f, 0);
        glVertex3f(-0.22f, 0, -0.22f);
        glVertex3f(-0.22f, 0, 0.22f);
        glVertex3f(0, 0.18f, 0);
        glEnd();
        glPopMatrix();
        glPopMatrix();
        glEnable(GL_TEXTURE_2D);
    }

    void drawShadows()
    {
        if (!ceilingLightOn)
            return;

        float floorShadow[16], beltShadow[16];
        float floorPlane[4] = {0.0f, 1.0f, 0.0f, -0.01f};
        float beltPlane[4] = {0.0f, 1.0f, 0.0f, -0.515f};
        makeShadowMatrix(floorShadow, floorPlane, ceilingPos);
        makeShadowMatrix(beltShadow, beltPlane, ceilingPos);

        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glColor4f(0.03f, 0.03f, 0.05f, 0.45f);

        glPushMatrix();
        glMultMatrixf(floorShadow);
        arm.draw(texMetal, true);
        glPopMatrix();

        glPushMatrix();
        glMultMatrixf(floorShadow);
        barrel.draw(-3.2f, 0.0f, -2.5f, 0.30f, 0, 0, 0, true);
        barrel.draw(3.2f, 0.0f, -2.5f, 0.30f, 0, 0, 0, true);
        glPopMatrix();

        conveyor.drawShadows(floorShadow, beltShadow);

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_TEXTURE_2D);
        glEnable(GL_LIGHTING);
    }

    void drawTransparentObjects()
    {
        glDisable(GL_TEXTURE_2D);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        glColor4f(0.4f, 0.8f, 1.0f, 0.22f);

        glPushMatrix();
        glTranslatef(0.0f, 0.55f, 0.2f);
        drawBox(3.2f, 1.1f, 0.04f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-1.6f, 0.55f, -1.15f);
        drawBox(0.04f, 1.1f, 2.7f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(1.6f, 0.55f, -1.15f);
        drawBox(0.04f, 1.1f, 2.7f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(-2.2f, 2.3f, -1.6f);
        glutSolidSphere(0.24, 16, 16);
        glPopMatrix();

        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
        glEnable(GL_TEXTURE_2D);
    }

public:
    FactoryScene()
    {
        isRunning = true;
        autoMode = true;
        ceilingLightOn = true;
        fogOn = true;
        beltTime = 0.0f;
        speedFactor = 1.0f;
        lastTime = 0;
    }

    void init()
    {
        glClearColor(0.06f, 0.07f, 0.10f, 1.0f);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_NORMALIZE);

        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        GLfloat ceilingAmb[] = {0.22f, 0.22f, 0.25f, 1.0f};
        GLfloat ceilingDiff[] = {0.95f, 0.95f, 0.95f, 1.0f};
        GLfloat ceilingSpec[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glLightfv(GL_LIGHT0, GL_AMBIENT, ceilingAmb);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, ceilingDiff);
        glLightfv(GL_LIGHT0, GL_SPECULAR, ceilingSpec);

        glEnable(GL_LIGHT1);
        GLfloat statusAmb[] = {0.05f, 0.05f, 0.05f, 1.0f};
        glLightfv(GL_LIGHT1, GL_AMBIENT, statusAmb);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, greenDiff);

        glEnable(GL_COLOR_MATERIAL);
        glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

        glEnable(GL_TEXTURE_2D);
        texFloor.Load("textures/floor.bmp");
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        texBelt.Load("textures/belt.bmp");
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        texBox.Load("textures/box.bmp");
        texMetal.Load("textures/metal.bmp");

        glEnable(GL_FOG);
        GLfloat fogColor[] = {0.06f, 0.07f, 0.10f, 1.0f};
        glFogfv(GL_FOG_COLOR, fogColor);
        glFogi(GL_FOG_MODE, GL_EXP2);
        glFogf(GL_FOG_DENSITY, 0.035f);

        barrel.load("models/barrel.obj");
        lastTime = glutGet(GLUT_ELAPSED_TIME);
    }

    void update()
    {
        int now = glutGet(GLUT_ELAPSED_TIME);
        float dt = (now - lastTime) / 1000.0f;
        lastTime = now;
        if (dt > 0.1f)
            dt = 0.1f;

        if (!isRunning)
            return;

        beltTime += 0.8f * dt * speedFactor;
        conveyor.update(dt, speedFactor);
        if (autoMode)
            arm.updateAuto(beltTime);
    }

    void render()
    {
        update();

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();
        cam.apply();

        if (ceilingLightOn)
            glEnable(GL_LIGHT0);
        else
            glDisable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_POSITION, ceilingPos);

        glLightfv(GL_LIGHT1, GL_DIFFUSE, isRunning ? greenDiff : redDiff);
        glLightfv(GL_LIGHT1, GL_POSITION, statusPos);

        if (fogOn)
            glEnable(GL_FOG);
        else
            glDisable(GL_FOG);

        drawFloorAndGrid();
        drawAxes(4.0f); // <-- أضف هذا السطر
        conveyor.draw(texMetal, texBelt, texBox, isRunning);
        drawShadows();
        drawStatusLamp();
        barrel.draw(-3.2f, 0.0f, -2.5f, 0.30f, 0.92f, 0.72f, 0.10f);
        barrel.draw(3.2f, 0.0f, -2.5f, 0.30f, 0.92f, 0.72f, 0.10f);
        arm.draw(texMetal);
        drawTransparentObjects();

        glutSwapBuffers();
    }

    void handleKey(unsigned char key)
    {
        switch (key)
        {
        case 'a':
        case 'A':
            autoMode = false;
            arm.rotateBase(5.0f);
            break;
        case 'd':
        case 'D':
            autoMode = false;
            arm.rotateBase(-5.0f);
            break;
        case 'w':
        case 'W':
            autoMode = false;
            arm.moveShoulder(4.0f);
            break;
        case 's':
        case 'S':
            autoMode = false;
            arm.moveShoulder(-4.0f);
            break;
        case 'q':
        case 'Q':
            autoMode = false;
            arm.moveElbow(4.0f);
            break;
        case 'e':
        case 'E':
            autoMode = false;
            arm.moveElbow(-4.0f);
            break;
        case 'o':
        case 'O':
            autoMode = false;
            arm.moveGrip(0.02f);
            break;
        case 'c':
        case 'C':
            autoMode = false;
            arm.moveGrip(-0.02f);
            break;
        case ' ':
            isRunning = !isRunning;
            break;
        case 't':
        case 'T':
            autoMode = !autoMode;
            break;
        case 'l':
        case 'L':
            ceilingLightOn = !ceilingLightOn;
            break;
        case 'f':
        case 'F':
            fogOn = !fogOn;
            break;
        case '[':
            if (speedFactor > 0.21f)
                speedFactor -= 0.2f;
            break;
        case ']':
            if (speedFactor < 3.0f)
                speedFactor += 0.2f;
            break;
        case '+':
        case '=':
            cam.zoom(-0.5f);
            break;
        case '-':
        case '_':
            cam.zoom(0.5f);
            break;
        case 'r':
        case 'R':
            cam.reset();
            arm.reset();
            speedFactor = 1.0f;
            break;
        case 27:
            exit(0);
            break;
        }
        glutPostRedisplay();
    }

    void handleSpecialKey(int key)
    {
        switch (key)
        {
        case GLUT_KEY_LEFT:
            cam.rotate(-5.0f, 0.0f);
            break;
        case GLUT_KEY_RIGHT:
            cam.rotate(5.0f, 0.0f);
            break;
        case GLUT_KEY_UP:
            cam.rotate(0.0f, 4.0f);
            break;
        case GLUT_KEY_DOWN:
            cam.rotate(0.0f, -4.0f);
            break;
        }
        glutPostRedisplay();
    }

    void handleMouse(int button, int state, int x, int y) { cam.onMouse(button, state, x, y); }
    void handleMotion(int x, int y) { cam.onMotion(x, y); }
};

#endif
