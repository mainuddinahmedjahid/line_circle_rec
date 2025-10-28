/* Code for Task #01: Bresenham's Line Drawing (Standard & Thick) */

#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define WIN_W 1000
#define WIN_H 700

// Coordinate transform: we'll use an orthographic projection with origin at center
// Set pixel drawing in integer coordinates (screen-space)
void setPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

// Draw a filled square centered at (cx,cy) with half-size r (integer)
void fillSquare(int cx, int cy, int r) {
    // r >= 0; draw all integer points inside square
    for (int dx = -r; dx <= r; dx++) {
        for (int dy = -r; dy <= r; dy++) {
            setPixel(cx + dx, cy + dy);
        }
    }
}

// 1a. Bresenham's line algorithm (integer) - handles all octants
void bresenhamLine(int x0, int y0, int x1, int y1) {
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0); // dy is negated for the error term setup
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;  // Initial error term

    int x = x0;
    int y = y0;
    while (1) {
        setPixel(x, y);
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { // e2 >= 2*dy (since dy is negative)
            err += dy;
            x += sx;
        }
        if (e2 <= dx) { // e2 <= 2*dx
            err += dx;
            y += sy;
        }
    }
}

// 1b. Thick line: draw a filled square (radius = thickness/2) at each Bresenham pixel
void thickBresenhamLine(int x0, int y0, int x1, int y1, int width) {
    if (width <= 1) {
        bresenhamLine(x0, y0, x1, y1);
        return;
    }
    int half = width / 2;
    int dx = abs(x1 - x0);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -abs(y1 - y0);
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    int x = x0;
    int y = y0;
    while (1) {
        fillSquare(x, y, half); // Draw the thickness square
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y += sy;
        }
    }
}

// Sample data for demonstration
int bres_lines[][4] = {
    {-380, 250, -200, 50},   // positive slope
    {-300, 300, -100, 300},  // horizontal
    {-240, 100, -240, -100}  // vertical
};
int n_bres_lines = sizeof(bres_lines) / (4 * sizeof(int));

int thick_lines[][5] = {
    { -300, -40, -100, -100, 3 },
    { -260, -120, -80, -200, 7 },
    { -200, -40, 20, -180, 11 }
};
int n_thick = sizeof(thick_lines) / (5 * sizeof(int));

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(1.0f);

    // Standard Bresenham Lines (Blue)
    glColor3f(0.0f, 0.0f, 1.0f);
    for (int i = 0; i < n_bres_lines; i++) {
        bresenhamLine(bres_lines[i][0], bres_lines[i][1], bres_lines[i][2], bres_lines[i][3]);
    }

    // Thick Bresenham Lines (Red/Orange gradient)
    for (int i = 0; i < n_thick; i++) {
        int w  = thick_lines[i][4];
        float shade = 0.15f + 0.7f * ( (float)w / 12.0f );
        glColor3f(1.0f - shade, 0.0f + 0.5f*shade, 0.0f);
        thickBresenhamLine(thick_lines[i][0], thick_lines[i][1], thick_lines[i][2], thick_lines[i][3], w);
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
    printf("Task 01: Bresenham Line Drawing & Thick Lines\n");
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Task 01 - Bresenham's Line Drawing");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glShadeModel(GL_FLAT);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}