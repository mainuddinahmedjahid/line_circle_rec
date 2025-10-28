/* Code for Task #02: Concentric Circles with Color Gradient */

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

// Midpoint circle algorithm (perimeter points) - not strictly required, but useful for outline
void midpointCirclePoints(int cx, int cy, int r) {
    int x = r;
    int y = 0;
    int d = 1 - r;
    while (x >= y) {
        setPixel(cx + x, cy + y); setPixel(cx + y, cy + x);
        setPixel(cx - y, cy + x); setPixel(cx - x, cy + y);
        setPixel(cx - x, cy - y); setPixel(cx - y, cy - x);
        setPixel(cx + y, cy - x); setPixel(cx + x, cy - y);

        y++;
        if (d < 0) {
            d += 2 * y + 1;
        } else {
            x--;
            d += 2 * (y - x) + 1;
        }
    }
}

// Draw a filled circle (disk) by horizontal spans
void filledCircle(int cx, int cy, int r) {
    // For each scanline from -r to r, compute half width
    for (int dy = -r; dy <= r; dy++) {
        int span = (int)floor(sqrt((double)(r*r - dy*dy)));
        for (int dx = -span; dx <= span; dx++) {
            setPixel(cx + dx, cy + dy);
        }
    }
}

// Concentric circles settings
int circle_center_x = 220;
int circle_center_y = 120;
int circle_start_r = 20;
int circle_count = 14;
int circle_gap = 10;   // radius increment per circle
int circle_thickness = 5; // thickness per ring (effective thickness is this value)

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(1.0f);

    // Concentric Circles with Gradient
    for (int i = 0; i < circle_count; i++) {
        int r = circle_start_r + i * circle_gap;
        
        // Gradient mapping: from inner (i=0) -> blue-ish, to outer -> red-ish
        float t = (float)i / (float)(circle_count - 1);
        float rcol = 0.2f + 0.8f * t;
        float gcol = 0.6f * (1.0f - t);
        float bcol = 1.0f - 0.7f * t;
        glColor3f(rcol, gcol, bcol);
        
        // Draw the ring: draw disk with radius r + thickness/2
        filledCircle(circle_center_x, circle_center_y, r + circle_thickness/2);
        
        // Erase inner part (draw background color) to create the ring thickness
        glColor3f(0.0f, 0.0f, 0.0f); // background assumed black
        filledCircle(circle_center_x, circle_center_y, r - circle_thickness/2);
    }
    
    // Draw an outline around the largest circle for clarity
    glColor3f(1.0f, 1.0f, 1.0f);
    midpointCirclePoints(circle_center_x, circle_center_y, circle_start_r + (circle_count-1)*circle_gap + circle_thickness/2);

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
    printf("Task 02: Concentric Circles with Color Gradient\n");
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Task 02 - Concentric Circles");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glShadeModel(GL_FLAT);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}