include <GL/freeglut.h>
#include <math.h>

//------------------- GLOBAL -----------------//
int windows[10];
int size = 0;

//------------------- STRUCT -----------------//
typedef struct {
    float xmin, ymin, xmax, ymax;
} Window;

typedef struct {
    float x, y;
} Point;

//-------------xmin, ymin, xmax, ymax-------------//
Window clipPolygon = {3, 3, 13, 12};   // polygon
Window clipLine    = {-5, -5, 5, 5};   // garis

//----------------- untuk cohen-sutherland ------------------//
typedef struct {
    Point a, b;
} Line;

Line lines[] = {
    {{-7,-7},  {7,7}},
    {{-6,3},   {-2,3}},
    {{1,-1},   {3,-4}},
    {{-4,0},   {2,-6}},
    {{7,-3},   {7,5}},
};
int lineCount = 5;

//----------------- untuk sutherland-hodgman  ------------------//
Point polygon[] = {
    {2, 5},
    {8, 10},
    {14, 5},
    {4, 4}
};
int polyCount = 4;

//----------------- untuk nyari M ------------------//
float M(Point p1, Point p2) {
    if (fabs(p2.x - p1.x) < 1e-6) return 1e9;
    return (p2.y - p1.y) / (p2.x - p1.x);
}

//----------------- COHEN–SUTHERLAND --------------//
int RegionCode(Point p, Window w) {
    int code = 0;
    if (p.x < w.xmin) code |= 1;  // L
    if (p.x > w.xmax) code |= 2;  // R
    if (p.y < w.ymin) code |= 4;  // B
    if (p.y > w.ymax) code |= 8;  // T
    return code;
}

Point Intersection(Point p1, Point p2, int code, Window w) {
    Point ip;
    float m = M(p1, p2);

    if (code & 1) {             	 		 // L
    	ip.x = w.xmin;
        ip.y = m * (w.xmin - p1.x) + p1.y;
    } else if (code & 2) {      			 // R
        ip.x = w.xmax;
        ip.y = m * (w.xmax - p1.x) + p1.y;
    } else if (code & 4) {       			 // B
        ip.y = w.ymin;
        ip.x = (w.ymin - p1.y) / m + p1.x;
    } else {                     			 // T
        ip.y = w.ymax;
        ip.x = (w.ymax - p1.y) / m + p1.x;
    }
    return ip;
}

int cohenSutherland(Point *p1, Point *p2, Window w) {
    int c1 = RegionCode(*p1, w);
    int c2 = RegionCode(*p2, w);

    while (1) {
        if ((c1 | c2) == 0) return 1;   // diterima
        if (c1 & c2) return 0;          // ditolak

        int out = c1 ? c1 : c2;
        Point p = Intersection(*p1, *p2, out, w);

        if (out == c1) {
            *p1 = p;
            c1 = RegionCode(*p1, w);
        } else {
            *p2 = p;
            c2 = RegionCode(*p2, w);
        }
    }
}

//---------------- SUTHERLAND–HODGMAN ----------------------//

int insideLeft(Point p, Window w)   { return p.x >= w.xmin; }
int insideRight(Point p, Window w)  { return p.x <= w.xmax; }
int insideBottom(Point p, Window w) { return p.y >= w.ymin; }
int insideTop(Point p, Window w)    { return p.y <= w.ymax; }

Point intersectLeft(Point p1, Point p2, Window w) {
    Point i; float m = M(p1,p2);
    i.x = w.xmin; i.y = m*(w.xmin-p1.x)+p1.y; return i;
}
Point intersectRight(Point p1, Point p2, Window w) {
    Point i; float m = M(p1,p2);
    i.x = w.xmax; i.y = m*(w.xmax-p1.x)+p1.y; return i;
}
Point intersectBottom(Point p1, Point p2, Window w) {
    Point i; float m = M(p1,p2);
    i.y = w.ymin; i.x = p1.x+(w.ymin-p1.y)/m; return i;
}
Point intersectTop(Point p1, Point p2, Window w) {
    Point i; float m = M(p1,p2);
    i.y = w.ymax; i.x = p1.x+(w.ymax-p1.y)/m; return i;
}

int clipEdge(Point *in, int n, Point *out, Window w,
             int (*inside)(Point,Window),
             Point (*intersect)(Point,Point,Window)) {
    int k = 0;
    for (int i=0;i<n;i++) {
        Point S = in[i];
        Point E = in[(i+1)%n];
        int Sin = inside(S,w);
        int Ein = inside(E,w);

        if (Sin && Ein) out[k++] = E;
        else if (Sin && !Ein) out[k++] = intersect(S,E,w);
        else if (!Sin && Ein) {
            out[k++] = intersect(S,E,w);
            out[k++] = E;
        }
    }
    return k;
}

int sutherlandHodgman(Point *poly, int n, Window w, Point *res) {
    Point t1[50], t2[50];
    for (int i=0;i<n;i++) t1[i]=poly[i];

    n = clipEdge(t1,n,t2,w,insideLeft,intersectLeft);
    n = clipEdge(t2,n,t1,w,insideRight,intersectRight);
    n = clipEdge(t1,n,t2,w,insideBottom,intersectBottom);
    n = clipEdge(t2,n,t1,w,insideTop,intersectTop);

    for (int i=0;i<n;i++) res[i]=t1[i];
    return n;
}

//----------------- untuk sudut pandang -------------------//
void init2D() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-20,20,-20,20);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClearColor(1,1,1,1);
}

//------------------ cartesius -----------------//
void drawcartesius() {
    glColor3f(0.7,0.7,0.7);
    glBegin(GL_LINES);
        glVertex2f(-100,0); glVertex2f(100,0);
        glVertex2f(0,-100); glVertex2f(0,100);
    glEnd();
}

void drawWindow(Window w) {
    glColor3f(0,0,0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(w.xmin, w.ymin);
        glVertex2f(w.xmax, w.ymin);
        glVertex2f(w.xmax, w.ymax);
        glVertex2f(w.xmin, w.ymax);
    glEnd();
}

//----------------- Output ----------------//
void beforePolygon() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawcartesius(); drawWindow(clipPolygon);
    glColor3f(1,0,0);
    glBegin(GL_POLYGON);
        for(int i=0;i<polyCount;i++)
            glVertex2f(polygon[i].x, polygon[i].y);
    glEnd();
    glutSwapBuffers();
}

void afterPolygon() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawcartesius(); drawWindow(clipPolygon);

    Point res[50];
    int n = sutherlandHodgman(polygon, polyCount, clipPolygon, res);

    glColor3f(0,0,1);
    glBegin(GL_POLYGON);
        for(int i=0;i<n;i++)
            glVertex2f(res[i].x, res[i].y);
    glEnd();
    glutSwapBuffers();
}

void beforeLine() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawcartesius(); drawWindow(clipLine);
    glColor3f(1,0,0);
    for(int i=0;i<lineCount;i++){
        glBegin(GL_LINES);
            glVertex2f(lines[i].a.x,lines[i].a.y);
            glVertex2f(lines[i].b.x,lines[i].b.y);
        glEnd();
    }
    glutSwapBuffers();
}

void afterLine() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawcartesius(); drawWindow(clipLine);
    glColor3f(0,0,1);
    for(int i=0;i<lineCount;i++){
        Point a=lines[i].a, b=lines[i].b;
        if(cohenSutherland(&a,&b,clipLine)){
            glBegin(GL_LINES);
                glVertex2f(a.x,a.y);
                glVertex2f(b.x,b.y);
            glEnd();
        }
    }
    glutSwapBuffers();
}

//----------------- Window ---------------//
void addWindow(const char *title, void (*disp)()) {
    windows[size++] = glutCreateWindow(title);
    glutDisplayFunc(disp);
    init2D();
}


void keyboard(unsigned char key,int x,int y){
    if(key=='q')
        for(int i=0;i<size;i++) glutDestroyWindow(windows[i]);
}


int main(int argc,char **argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);

    glutInitWindowSize(400,400);
    glutInitWindowPosition(50,0);
    addWindow("Before Polygon", beforePolygon);

    glutInitWindowPosition(500,0);
    addWindow("After Polygon", afterPolygon);

    glutInitWindowPosition(50,450);
    addWindow("Before Line", beforeLine);

    glutInitWindowPosition(500,450);
    addWindow("After Line", afterLine);

    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}