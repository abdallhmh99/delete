#include <windows.h>
#include <GL/freeglut.h>
#include "FactoryScene.h"

FactoryScene scene;

void display() { scene.render(); }

void reshape(int w, int h)
{
    if (h == 0)
        h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, static_cast<double>(w) / static_cast<double>(h), 0.1, 100.0);
    // عيد OpenGL إلى مصفوفة النموذج والعرض، لأن كل أوامر التحويل والرسم التالية (glTranslatef, glRotatef, gluLookAt) يجب أن تتم على هذه المصفوفة.
    glMatrixMode(GL_MODELVIEW);
}
// تمرير الزر المضغوط الى الدالة
void keyboard(unsigned char key, int x, int y)
{
    (void)x; // فقط لازالة التحذير
    (void)y;
    scene.handleKey(key);
}
void specialKeys(int key, int x, int y)
{
    (void)x;
    (void)y;
    scene.handleSpecialKey(key);
}
void mouse(int button, int state, int x, int y) { scene.handleMouse(button, state, x, y); } // تستدعى عند النقر على زر الماوس او رفعه
void motion(int x, int y) { scene.handleMotion(x, y); }                                     // تستدعى باستمرار لمراقبة موقع مئشر الماوس

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 650);
    glutInitWindowPosition(80, 60);
    glutCreateWindow("Smart Factory Robotic Arm - OpenGL 3D");

    scene.init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);

    glutMainLoop();
    return 0;
}
