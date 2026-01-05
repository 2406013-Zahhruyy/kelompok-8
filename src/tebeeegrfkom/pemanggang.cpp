#include <GL/glut.h>

/* ================= KUBUS 3D ================= */
void kubus(float x, float y, float z) {
    glBegin(GL_QUADS);

    // Depan
    glVertex3f(-x, -y,  z);
    glVertex3f( x, -y,  z);
    glVertex3f( x,  y,  z);
    glVertex3f(-x,  y,  z);

    // Belakang
    glVertex3f(-x, -y, -z);
    glVertex3f(-x,  y, -z);
    glVertex3f( x,  y, -z);
    glVertex3f( x, -y, -z);

    // Kiri
    glVertex3f(-x, -y, -z);
    glVertex3f(-x, -y,  z);
    glVertex3f(-x,  y,  z);
    glVertex3f(-x,  y, -z);

    // Kanan
    glVertex3f( x, -y, -z);
    glVertex3f( x,  y, -z);
    glVertex3f( x,  y,  z);
    glVertex3f( x, -y,  z);

    // Atas
    glVertex3f(-x,  y, -z);
    glVertex3f(-x,  y,  z);
    glVertex3f( x,  y,  z);
    glVertex3f( x,  y, -z);

    // Bawah
    glVertex3f(-x, -y, -z);
    glVertex3f( x, -y, -z);
    glVertex3f( x, -y,  z);
    glVertex3f(-x, -y,  z);

    glEnd();
}

/* ================= PEMANGGANG SATE 3D ================= */
void pemanggang3D() {

    /* ===== BADAN PEMANGGANG ===== */
    glColor3f(0.15, 0.15, 0.15);
    glPushMatrix();
        glTranslatef(0, 0.6, 0);
        kubus(1.6, 0.25, 0.6);
    glPopMatrix();

    /* ===== KAKI ===== */
    glColor3f(0.1, 0.1, 0.1);

    float kakiX[4] = {-1.4, 1.4, -1.4, 1.4};
    float kakiZ[4] = {-0.5, -0.5, 0.5, 0.5};

    for (int i = 0; i < 4; i++) {
        glPushMatrix();
            glTranslatef(kakiX[i], -0.4, kakiZ[i]);
            kubus(0.08, 0.9, 0.08);
        glPopMatrix();
    }

    /* ===== RAK BAWAH ===== */
    glColor3f(0.4, 0.4, 0.4);
    glPushMatrix();
        glTranslatef(0, -0.2, 0);
        kubus(1.2, 0.05, 0.4);
    glPopMatrix();

    /* ===== KISI ATAS ===== */
    glColor3f(0.7, 0.7, 0.7);
    for (float x = -1.3; x <= 1.3; x += 0.25) {
        glPushMatrix();
            glTranslatef(x, 0.9, 0);
            kubus(0.02, 0.02, 0.55);
        glPopMatrix();
    }
}

/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(4, 3, 6,   // kamera
              0, 0, 0,   // lihat ke tengah
              0, 1, 0);  // atas

    glRotatef(-20, 1, 0, 0);
    glRotatef(25, 0, 1, 0);

    pemanggang3D();

    glutSwapBuffers();
}

/* ================= INIT ================= */
void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, 1.3, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Pemanggang Sate 3D");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}