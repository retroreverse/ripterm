/* Draw a cubic Bezier curve through the specified end points. */

extern double DrawVectorValue;  /* Referenced by DrawVector */
extern float DrawVectorTable;  /* Referenced by DrawVector */
extern void moveto(int, int), lineto(int, int), setcolor(int);

/* Draw a cubic Bezier curve through the specified end points. Called by RipCommand. */
void DrawVector(int x0, int y0, int x1, int y1, int x2, int y2,
                int x3, int y3, int steps, int color)
{
    double step;  /* Local copy of DrawVectorValue */
    volatile double t;
    double square, cube, start, back, triple, tripleSq;  /* Square, Cube, Starting position, Back, Triple, Triple sq */
    double second, first, delta, rest;  /* Second, First, Delta, Rest */
    double ax, ay, bx, by, cx, cy, dx, dy;  /* Passed to moveto, Ay, Bx, By, Cx, Cy, Dx, Dy */

    ax = x0;
    ay = y0;
    bx = x1;
    by = y1;
    cx = x2;
    cy = y2;
    dx = x3;
    dy = y3;
    if (steps <= 0)
        step = DrawVectorValue;
    else
        step = 1.0 / steps;
    moveto(ax, ay);
    setcolor(color);
    t = 0.0;
    while (t <= 1.0) {
        square = t * t;
        cube = t * square;
        rest = 1.0 - t;
        delta = t - 1.0;
        start = rest * rest * rest;
        back = delta * delta;
        triple = DrawVectorTable * t;
        tripleSq = DrawVectorTable * square;
        second = tripleSq * rest;
        first = triple * back;
        lineto(ax * start + first * bx + second * cx + dx * cube,
               ay * start + first * by + second * cy + dy * cube);
        t += step;
    }
    if (t > 1.0)
        lineto(x3, y3);
}
