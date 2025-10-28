/* Code for Task #03: Liang-Barsky Line Clipping */

#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define WIN_W 1000
#define WIN_H 700

// Coordinate transform utilities
void setPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Utility for drawing a line for demonstration (using float to integer conversion)
void bresenhamLine(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    int x = x0;
    int y = y0;
    while (1) {
        setPixel(x, y);
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x += sx; }
        if (e2 <= dx) { err += dx; y += sy; }
    }
}

// Liang-Barsky clipping algorithm
bool liangBarskyClip(float x0, float y0, float x1, float y1,
                     float xmin, float ymin, float xmax, float ymax,
                     float *cx0, float *cy0, float *cx1, float *cy1) {
    float dx = x1 - x0;
    float dy = y1 - y0;
    // p = -dx, dx, -dy, dy
    float p[4] = {-dx, dx, -dy, dy};
    // q = x0-xmin, xmax-x0, y0-ymin, ymax-y0
    float q[4] = {x0 - xmin, xmax - x0, y0 - ymin, ymax - y0};
    float u1 = 0.0f, u2 = 1.0f; // clipped t-range [u1, u2]

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) { // Line parallel to a boundary
            if (q[i] < 0) return false; // Parallel and outside
        } else {
            float u = q[i] / p[i];
            if (p[i] < 0) { // Outside -> Inside, update u1 (max entry)
                if (u > u1) u1 = u;
            } else { // Inside -> Outside, update u2 (min exit)
                if (u < u2) u2 = u;
            }
        }
    }
    if (u1 > u2) return false; // Line rejected

    // Calculate clipped endpoints
    *cx0 = x0 + u1 * dx;
    *cy0 = y0 + u1 * dy;
    *cx1 = x0 + u2 * dx;
    *cy1 = y0 + u2 * dy;
    return true;
}

// Utility to draw an axis-aligned rectangle frame (window) using points
void drawRectFrame(int xmin, int ymin, int xmax, int ymax) {
    // top and bottom horizontal
    for (int x = xmin; x <= xmax; x++) { setPixel(x, ymin); setPixel(x, ymax); }
    // left and right vertical
    for (int y = ymin; y <= ymax; y++) { setPixel(xmin, y); setPixel(xmax, y); }
}

// Sample data for clipping demonstration
float clip_lines[][4] = {
    { -30.0f, -150.0f,  260.0f,  50.0f }, // Partially out
    { 100.0f, -260.0f,  380.0f, -20.0f }, // Partially out
    { 0.0f, 0.0f, 400.0f, 300.0f },       // Mostly outside, crosses corner
    { 180.0f, -80.0f,  280.0f,  140.0f }, // Fully inside
    { 160.0f, -250.0f,  160.0f,  250.0f }  // vertical across window
};
int n_clip_lines = sizeof(clip_lines) / (4 * sizeof(float));

// clipping window (rectangle)
int clip_xmin = 100;
int clip_ymin = -200;
int clip_xmax = 360;
int clip_ymax = 100;


void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(1.0f);

    // Draw clipping window frame (Yellow)
    glColor3f(1.0f, 1.0f, 0.0f);
    drawRectFrame(clip_xmin, clip_ymin, clip_xmax, clip_ymax);

    // Draw original lines (gray) and clipped parts (green)
    for (int i = 0; i < n_clip_lines; i++) {
        float x0 = clip_lines[i][0];
        float y0 = clip_lines[i][1];
        float x1 = clip_lines[i][2];
        float y1 = clip_lines[i][3];

        // Draw original line in light gray
        glColor3f(0.5f, 0.5f, 0.5f);
        bresenhamLine((int)round(x0), (int)round(y0), (int)round(x1), (int)round(y1));

        // Perform clipping
        float cx0, cy0, cx1, cy1;
        bool ok = liangBarskyClip(x0, y0, x1, y1,
                                  (float)clip_xmin, (float)clip_ymin, (float)clip_xmax, (float)clip_ymax,
                                  &cx0, &cy0, &cx1, &cy1);
        if (ok) {
            glColor3f(0.0f, 1.0f, 0.0f); // Green for clipped segment
            bresenhamLine((int)round(cx0), (int)round(cy0), (int)round(cx1), (int)round(cy1));
        }
    }

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-WIN_W/2, WIN_W/2 - 1, -WIN_H/2, WIN_H/2 - 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 27 || key == 'q' || key == 'Q') exit(0);
}

int main(int argc, char** argv) {
    printf("Task 03: Liang-Barsky Line Clipping\n");
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Task 03 - Liang-Barsky Line Clipping");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glShadeModel(GL_FLAT);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}