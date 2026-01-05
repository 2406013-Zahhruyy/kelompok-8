#include <GL/glut.h>

/* ================= TUSUK SATE ================= */
void tusukSate() {
    glColor3f(0.85f, 0.7f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(-0.02f, 0.0f);
        glVertex2f( 0.02f, 0.0f);
        glVertex2f( 0.02f, 1.4f);
        glVertex2f(-0.02f, 1.4f);
    glEnd();
}

/* ================= IKAN PIPIH ================= */
void ikanPipih() {
    glColor3f(0.5f, 0.3f, 0.15f);

    // badan
    glBegin(GL_POLYGON);
        glVertex2f(-0.15f,  0.00f);
        glVertex2f(-0.08f,  0.10f);
        glVertex2f( 0.10f,  0.08f);
        glVertex2f( 0.15f,  0.00f);
        glVertex2f( 0.10f, -0.08f);
        glVertex2f(-0.08f, -0.10f);
    glEnd();

    // ekor
    glBegin(GL_TRIANGLES);
        glVertex2f(0.15f,  0.00f);
        glVertex2f(0.25f,  0.10f);
        glVertex2f(0.25f, -0.10f);
    glEnd();
}

/* ================= SATU SATE ================= */
void satuSate() {
    tusukSate();

    glPushMatrix();
    glTranslatef(0.0f, 0.7f, 0.0f);
    ikanPipih();
    glPopMatrix();
}

/* ================= 5 SATE ================= */
void limaSate() {
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef((i - 2) * 0.6f, 0.0f, 0.0f);
        satuSate();
        glPopMatrix();
    }
}

/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    limaSate();

    glFlush();
}

/* ================= INIT ================= */
void init() {
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    // TAMPILAN 2D (AMAN & JELAS)
    gluOrtho2D(-2, 2, -0.5, 2);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Sate Ikan Pipih");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}