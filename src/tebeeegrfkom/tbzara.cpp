#include <GL/glut.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265
#endif

float angleY = 0.0f;

/* ================= BATU BATA BAWAH ================= */
void drawBatabawah(float outerR, float height) {
    int rows = 5;
    int segs = 60;
    float rowH = height / rows;

    for (int r = 0; r < rows; r++) {
        float y0 = r * rowH;
        float y1 = (r + 1) * rowH;

        if (r % 2 == 0) glColor3f(0.65f, 0.2f, 0.1f);
        else            glColor3f(0.8f, 0.35f, 0.25f);

        glBegin(GL_QUAD_STRIP);
        for (int s = 0; s <= segs; s++) {
            float theta = (2.0f * M_PI * s) / segs;
            float x = outerR * cos(theta);
            float z = outerR * sin(theta);

            glNormal3f(cos(theta), 0.0f, sin(theta));
            glVertex3f(x, y1, z);
            glVertex3f(x, y0, z);
        }
        glEnd();
    }
}

void drawWastapel() {
    int sides = 8; // jumlah sisi lingkaran (oktagon)
    
    // Tinggi layer
    float y[6] = {0.22, 0.70, 0.80, 0.90, 0.95, 1.05}; //ukuran tinggi pendeeknya/besar kecilnya
    //layer (alas besar, perut kecil, mulut besar)
    float r[6] = {0.20, 0.15, 0.80, 0.15, 0.22, 0.50}; //radius ukuran besar kecilnya si batu

    // Koordinat X/Z tiap sisi (manual, mendekati lingkaran oktagon)
    float x[8] = { 1.0, 0.71, 0.0, -0.71, -1.0, -0.71, 0.0, 0.71 };
    float z[8] = { 0.0, 0.71, 1.0, 0.71, 0.0, -0.71, -1.0, -0.71 };

    glColor3f(0.4f, 0.4f, 0.4f); // warna wastapel

    for (int layer = 0; layer < 5; layer++) { // total 6 layer ? 5 "quad" layer
        for (int i = 0; i < sides; i++) {
            int next = (i + 1) % sides;

            // Vertex bawah layer
            float x0b = r[layer] * x[i];
            float z0b = r[layer] * z[i];
            float x1b = r[layer] * x[next];
            float z1b = r[layer] * z[next];

            // Vertex atas layer
            float x0t = r[layer+1] * x[i];
            float z0t = r[layer+1] * z[i];
            float x1t = r[layer+1] * x[next];
            float z1t = r[layer+1] * z[next];

            // Quad ? 2 segitiga
            glBegin(GL_TRIANGLES);
                // segitiga 1
                glVertex3f(x0b, y[layer], z0b);
                glVertex3f(x1b, y[layer], z1b);
                glVertex3f(x1t, y[layer+1], z1t);

                // segitiga 2
                glVertex3f(x0b, y[layer], z0b);
                glVertex3f(x1t, y[layer+1], z1t);
                glVertex3f(x0t, y[layer+1], z0t);
            glEnd();
        }
    }
}


/* ================= DISPLAY ================= */
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    glTranslatef(0.0f, -0.5f, -4.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    // GLfloat mat_diffuse[]  = {0.9f, 0.85f, 0.6f, 1.0f};  // emas
    // GLfloat mat_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    // GLfloat mat_shine[]    = {90.0f};                   // sangat mengkilap


    // glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    // glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    // glMaterialfv(GL_FRONT, GL_SHININESS, mat_shine);
    

    drawBatabawah(0.8f, 0.5f);
    drawWastapel();

    glutSwapBuffers();
}

/* ================= RESHAPE ================= */
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

/* ================= MAIN ================= */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Draft Zahra - Solid Octahedron (Scaled)");

     glEnable(GL_DEPTH_TEST);
    // glEnable(GL_LIGHTING);
    // glEnable(GL_LIGHT0);
     glEnable(GL_NORMALIZE);

    // GLfloat lightPos[]  = {2.0f, 4.0f, 5.0f, 1.0f};
    // GLfloat lightDiff[] = {1.0f, 1.0f, 1.0f, 1.0f};
    // GLfloat lightAmb[]  = {0.2f, 0.2f, 0.2f, 1.0f};

    // glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    // glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    // glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMainLoop();

    return 0;
}