#include <GL/glut.h>
#include <cmath>

float rotY = 0.0f;

/* ================= BATANG (SILINDER) ================= */
void cylinder(float r, float h) {
    int slices = 24;
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= slices; i++) {
        float a = 2.0f * 3.14159f * i / slices;
        glVertex3f(cos(a) * r, 0, sin(a) * r);
        glVertex3f(cos(a) * r, h, sin(a) * r);
    }
    glEnd();
}

/* ================= POHON ================= */
void drawTree() {
    // batang utama
    glColor3f(0.55f, 0.27f, 0.07f);
    cylinder(0.15f, 2.0f);

    // cabang kiri
    glPushMatrix();
    glTranslatef(0, 1.6f, 0);
    glRotatef(-35, 0, 0, 1);
    cylinder(0.08f, 0.6f);

    glTranslatef(0, 1.6f, 0);
    glScalef(0.35f, 0.35f, 0.35f);   // ukuran daun
    glColor3f(0.2f, 0.8f, 0.3f);
    glutSolidDodecahedron();
    glPopMatrix();

    // cabang kanan
    glPushMatrix();
    glTranslatef(0, 1.6f, 0);
    glRotatef(35, 0, 0, 1);
    glColor3f(0.55f, 0.27f, 0.07f);
    cylinder(0.08f, 0.6f);

    glTranslatef(0, 1.6f, 0);
    glScalef(0.35f, 0.35f, 0.35f);
    glColor3f(0.2f, 0.7f, 0.3f);
    glutSolidDodecahedron();
    glPopMatrix();

    // daun atas
    glPushMatrix();
    glTranslatef(0, 2.8f, 0);
    glScalef(0.55f, 0.55f, 0.55f);
    glColor3f(0.2f, 0.9f, 0.3f);
    glutSolidDodecahedron();
    glPopMatrix();
}

/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        2.5, 2.0, 4.0,
        0.0, 1.0, 0.0,
        0.0, 1.0, 0.0
    );

    glRotatef(rotY, 0, 1, 0);

    drawTree();

    glutSwapBuffers();
}

/* ================= RESHAPE ================= */
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 1.0, 100.0);
}

/* ================= KEYBOARD ================= */
void keyboard(unsigned char key, int x, int y) {
    if (key == 'a') rotY -= 5;
    if (key == 'd') rotY += 5;
    glutPostRedisplay();
}

/* ================= INIT ================= */
void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.6f, 0.6f, 0.6f, 1.0f);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 1000);
    glutCreateWindow("pohon");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}   