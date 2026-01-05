#include <GL/glut.h>
#include <cmath>

float rotY = 0.0f;

/* ================= BATANG ================= */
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

/* ================= APEL (LEBIH BESAR) ================= */
void apel(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.12, 20, 20); // DIBESARKAN
    glPopMatrix();
}

/* ================= DAUN + APEL ================= */
void daunDenganApel(float skala) {
    // daun
    glPushMatrix();
    glScalef(skala, skala, skala);
    glColor3f(0.2f, 0.8f, 0.3f);
    glutSolidDodecahedron();
    glPopMatrix();

    // apel DI LUAR daun (melingkar)
    float r = skala * 1.8f; // JARAK KELUAR DAUN
    apel( r,  0.0f,  0.0f);
    apel(-r,  0.0f,  0.0f);
    apel(0.0f,  0.0f,  r);
    apel(0.0f,  0.0f, -r);
    apel( r*0.7f,  0.2f,  r*0.7f);
}

/* ================= POHON ================= */
void drawTree() {
    // batang utama
    glColor3f(0.55f, 0.27f, 0.07f);
    cylinder(0.15f, 1.2f);

    // cabang kiri
    glPushMatrix();
    glTranslatef(0, 1.0f, 0);
    glRotatef(-35, 0, 0, 1);
    cylinder(0.08f, 0.6f);
    glTranslatef(0, 0.6f, 0);
    daunDenganApel(0.35f);
    glPopMatrix();

    // cabang kanan
    glPushMatrix();
    glTranslatef(0, 1.0f, 0);
    glRotatef(35, 0, 0, 1);
    cylinder(0.08f, 0.6f);
    glTranslatef(0, 0.6f, 0);
    daunDenganApel(0.35f);
    glPopMatrix();

    // daun atas
    glPushMatrix();
    glTranslatef(0, 1.8f, 0);
    daunDenganApel(0.55f);
    glPopMatrix();
}

/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(2.5, 2.0, 4.0,
              0.0, 1.0, 0.0,
              0.0, 1.0, 0.0);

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
    glClearColor(0.6f, 0.6f, 0.6f, 1);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Pohon Apel - Apel Terlihat");

    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}