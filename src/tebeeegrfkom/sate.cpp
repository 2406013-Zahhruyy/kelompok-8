#include <GL/glut.h>
#include <cmath>

float rotY = 0.0f;

/* ================= SILINDER ================= */
void cylinder(float r, float h) {
    int slices = 20;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; i++) {
        float a = 2.0f * 3.14159f * i / slices;
        glVertex3f(cos(a) * r, 0, sin(a) * r);
        glVertex3f(cos(a) * r, h, sin(a) * r);
    }
    glEnd();
}

/* ================= DAGING SEGITIGA ================= */
void dagingSegitiga() {
    glBegin(GL_TRIANGLES);
    // depan
    glVertex3f(0, 0.1f, 0.05f);
    glVertex3f(-0.1f, -0.1f, 0.05f);
    glVertex3f(0.1f, -0.1f, 0.05f);
    // belakang
    glVertex3f(0, 0.1f, -0.05f);
    glVertex3f(0.1f, -0.1f, -0.05f);
    glVertex3f(-0.1f, -0.1f, -0.05f);
    glEnd();
}

/* ================= SATU SATE ================= */
void satuSate() {
    // tusuk sate
    glColor3f(0.8f, 0.6f, 0.3f);
    cylinder(0.03f, 1.6f);

    // potongan daging (acak bentuk)
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(0, 0.3f + i * 0.25f, 0);
        glColor3f(0.6f, 0.3f, 0.15f);

        if (i == 0) {
            glutSolidSphere(0.1, 16, 16);          // bulat
        }
        else if (i == 1) {
            glutSolidCube(0.18);                  // kotak
        }
        else if (i == 2) {
            glScalef(1.2f, 0.8f, 1.0f);            // oval
            glutSolidSphere(0.1, 16, 16);
        }
        else if (i == 3) {
            dagingSegitiga();                     // segitiga
        }
        else {
            glScalef(0.8f, 1.2f, 1.0f);            // bentuk tak beraturan
            glutSolidCube(0.18);
        }

        glPopMatrix();
    }
}

/* ================= 5 SATE ================= */
void drawSate5() {
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef((i - 2) * 0.45f, 0, 0);
        satuSate();
        glPopMatrix();
    }
}

/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(2.5, 2.0, 4.0,
              0.0, 0.8, 0.0,
              0.0, 1.0, 0.0);

    glRotatef(rotY, 0, 1, 0);
    drawSate5();

    glutSwapBuffers();
}

/* ================= RESHAPE ================= */
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (float)w / h, 1, 100);
}

/* ================= KEYBOARD ================= */
void keyboard(unsigned char key, int, int) {
    if (key == 'a') rotY -= 5;
    if (key == 'd') rotY += 5;
    glutPostRedisplay();
}

/* ================= INIT ================= */
void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.7f, 0.7f, 0.7f, 1);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Sate 3D - Bentuk Berbeda");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}