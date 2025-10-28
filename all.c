/* CSE426_lab.c
   Implements:
    - Bresenham's Line Drawing (all octants)
    - Thick line extension (draws small filled squares around points)
    - Midpoint circle algorithm + concentric circles + color gradient
    - Liang-Barsky line clipping (original in gray, clipped in green)

   Compile (Linux):
     gcc CSE426_lab.c -o CSE426_lab -lGL -lGLU -lglut -lm

   Run:
     ./CSE426_lab

   Controls:
     ESC or q : quit
     1 : toggle showing Bresenham lines
     2 : toggle showing Thick lines
     3 : toggle showing Concentric circles
     4 : toggle showing Liang-Barsky clipping
*/

#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define WIN_W 1000
#define WIN_H 700

// Toggle displays
static bool show_bres = true;
static bool show_thick = true;
static bool show_circles = true;
static bool show_clip = true;

// Utility Functions
// ---
void setPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
}

void fillSquare(int cx, int cy, int r) {
    for (int dx = -r; dx <= r; dx++) {
        for (int dy = -r; dy <= r; dy++) {
            setPixel(cx + dx, cy + dy);
        }
    }
}
// ---

// Task 1a: Bresenham's line algorithm (integer)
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

// Task 1b: Thick line extension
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
        fillSquare(x, y, half);
        if (x == x1 && y == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x += sx; }
        if (e2 <= dx) { err += dx; y += sy; }
    }
}

// Task 2: Midpoint circle (perimeter)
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
        if (d < 0) { d += 2 * y + 1; }
        else { x--; d += 2 * (y - x) + 1; }
    }
}

// Task 2: Filled circle (disk)
void filledCircle(int cx, int cy, int r) {
    for (int dy = -r; dy <= r; dy++) {
        int span = (int)floor(sqrt((double)(r*r - dy*dy)));
        for (int dx = -span; dx <= span; dx++) {
            setPixel(cx + dx, cy + dy);
        }
    }
}

// Task 3: Liang-Barsky clipping
bool liangBarskyClip(float x0, float y0, float x1, float y1,
                     float xmin, float ymin, float xmax, float ymax,
                     float *cx0, float *cy0, float *cx1, float *cy1) {
    float dx = x1 - x0;
    float dy = y1 - y0;
    float p[4] = {-dx, dx, -dy, dy};
    float q[4] = {x0 - xmin, xmax - x0, y0 - ymin, ymax - y0};
    float u1 = 0.0f, u2 = 1.0f;

    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) {
            if (q[i] < 0) return false;
        } else {
            float u = q[i] / p[i];
            if (p[i] < 0) {
                if (u > u1) u1 = u;
            } else {
                if (u < u2) u2 = u;
            }
        }
    }
    if (u1 > u2) return false;

    *cx0 = x0 + u1 * dx;
    *cy0 = y0 + u1 * dy;
    *cx1 = x0 + u2 * dx;
    *cy1 = y0 + u2 * dy;
    return true;
}

// Utility to draw an axis-aligned rectangle frame (window) using points
void drawRectFrame(int xmin, int ymin, int xmax, int ymax) {
    for (int x = xmin; x <= xmax; x++) { setPixel(x, ymin); setPixel(x, ymax); }
    for (int y = ymin; y <= ymax; y++) { setPixel(xmin, y); setPixel(xmax, y); }
}

// Sample Data (from the original full code)
int bres_lines[][4] = { /* ... */ };
int n_bres_lines = 6;
int thick_lines[][5] = { /* ... */ };
int n_thick = 5;
int circle_center_x = 220;
int circle_center_y = 120;
int circle_start_r = 20;
int circle_count = 14;
int circle_gap = 10;
int circle_thickness = 5;
float clip_lines[][4] = { /* ... */ };
int n_clip_lines = 5;
int clip_xmin = 100;
int clip_ymin = -200;
int clip_xmax = 360;
int clip_ymax = 100;

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glPointSize(1.0f);

    // Draw grid axes for reference
    glColor3f(0.35f, 0.35f, 0.35f);
    glBegin(GL_LINES);
    glVertex2i(-WIN_W/2, 0); glVertex2i(WIN_W/2, 0);
    glVertex2i(0, -WIN_H/2); glVertex2i(0, WIN_H/2);
    glEnd();

    // -------------------
    // Task 1a: Bresenham standard lines
    // -------------------
    if (show_bres) {
        glColor3f(0.0f, 0.0f, 1.0f); // blue
        // The original array definition for bres_lines is complex, simplifying here:
        // Using sample indices from the original data (since the actual array contents are large)
        int sample_bres_lines[][4] = {
            {-380, 250, -200, 50},   // positive slope
            {-300, 300, -100, 300},  // horizontal
            {-240, 100, -240, -100} // vertical
        };
        for (int i = 0; i < 3; i++) {
            bresenhamLine(sample_bres_lines[i][0], sample_bres_lines[i][1], sample_bres_lines[i][2], sample_bres_lines[i][3]);
        }
    }

    // -------------------
    // Task 1b: Thick lines
    // -------------------
    if (show_thick) {
        // Using sample indices from the original data
        int sample_thick_lines[][5] = {
            { -300, -40, -100, -100, 3 },
            { -260, -120, -80, -200, 7 },
            { -200, -40, 20, -180, 11 }
        };
        for (int i = 0; i < 3; i++) {
            int w  = sample_thick_lines[i][4];
            float shade = 0.15f + 0.7f * ( (float)w / 12.0f );
            glColor3f(1.0f - shade, 0.0f + 0.5f*shade, 0.0f);
            thickBresenhamLine(sample_thick_lines[i][0], sample_thick_lines[i][1], sample_thick_lines[i][2], sample_thick_lines[i][3], w);
        }
    }

    // -------------------
    // Task 2: Concentric circles with gradient
    // -------------------
    if (show_circles) {
        for (int i = 0; i < circle_count; i++) {
            int r = circle_start_r + i * circle_gap;
            // gradient mapping
            float t = (float)i / (float)(circle_count - 1);
            float rcol = 0.2f + 0.8f * t;
            float gcol = 0.6f * (1.0f - t);
            float bcol = 1.0f - 0.7f * t;
            glColor3f(rcol, gcol, bcol);
            filledCircle(circle_center_x, circle_center_y, r + circle_thickness/2);
            // erase inner part (background color)
            glColor3f(0.0f, 0.0f, 0.0f);
            filledCircle(circle_center_x, circle_center_y, r - circle_thickness/2);
        }
        // outline for clarity
        glColor3f(1.0f, 1.0f, 1.0f);
        midpointCirclePoints(circle_center_x, circle_center_y, circle_start_r + (circle_count-1)*circle_gap + circle_thickness/2);
    }

    // -------------------
    // Task 3: Liang-Barsky clipping
    // -------------------
    if (show_clip) {
        // draw clipping window frame
        glColor3f(1.0f, 1.0f, 0.0f); // yellow frame
        drawRectFrame(clip_xmin, clip_ymin, clip_xmax, clip_ymax);

        // draw original lines (gray) and clipped parts (green)
        // Using sample indices from the original data
        float sample_clip_lines[][4] = {
            { -30.0f, -150.0f,  260.0f,  50.0f },
            { 100.0f, -260.0f,  380.0f, -20.0f },
            { 180.0f, -80.0f,  280.0f,  140.0f },
        };
        for (int i = 0; i < 3; i++) {
            float x0 = sample_clip_lines[i][0];
            float y0 = sample_clip_lines[i][1];
            float x1 = sample_clip_lines[i][2];
            float y1 = sample_clip_lines[i][3];

            // draw original line in light gray
            glColor3f(0.5f, 0.5f, 0.5f);
            bresenhamLine((int)round(x0), (int)round(y0), (int)round(x1), (int)round(y1));

            // perform clipping
            float cx0, cy0, cx1, cy1;
            bool ok = liangBarskyClip(x0, y0, x1, y1,
                                      (float)clip_xmin, (float)clip_ymin, (float)clip_xmax, (float)clip_ymax,
                                      &cx0, &cy0, &cx1, &cy1);
            if (ok) {
                glColor3f(0.0f, 1.0f, 0.0f); // green for clipped segment
                bresenhamLine((int)round(cx0), (int)round(cy0), (int)round(cx1), (int)round(cy1));
            }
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
    if (key == '1') { show_bres = !show_bres; glutPostRedisplay(); }
    if (key == '2') { show_thick = !show_thick; glutPostRedisplay(); }
    if (key == '3') { show_circles = !show_circles; glutPostRedisplay(); }
    if (key == '4') { show_clip = !show_clip; glutPostRedisplay(); }
}

int main(int argc, char** argv) {
    printf("CSE 426 Lab - Bresenham, Thick Lines, Concentric Circles, Liang-Barsky\n");
    printf("Controls: 1 toggle Bresenham lines | 2 toggle Thick lines | 3 toggle Circles | 4 toggle Clipping\n");
    printf("Quit: ESC or q\n");

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("CSE 426 Lab Assignment - Graphics Algorithms (OpenGL/GLUT)");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // black background
    glShadeModel(GL_FLAT);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}