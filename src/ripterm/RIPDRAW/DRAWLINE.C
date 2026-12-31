/* Draw line. */

extern int far line();
extern int far putpixel();
extern int far setcolor();

/* Draw line. Uses putpixel and line. */
void far DrawLine(int x, int y, long corner, int width, int height, int ink)
{
    putpixel(x, y, height);
    putpixel((*(int *)(char *)&corner), y, height);
    putpixel(x, (*(int *)((char *)&corner + 2)), height);
    putpixel(corner, height);
    setcolor(width);
    line(x + 1, y, (*(int *)(char *)&corner) - 1, y);
    line(x, y + 1, x, (*(int *)((char *)&corner + 2)) - 1);
    setcolor(ink);
    line((*(int *)(char *)&corner), y + 1, (*(int *)(char *)&corner), (*(int
        *)((char *)&corner + 2)) - 1);
    line(x + 1, (*(int *)((char *)&corner + 2)), (*(int *)(char *)&corner) -
        1, (*(int *)((char *)&corner + 2)));
}
