/* Two tone rectangle corners. */

extern int far putpixel();
extern int far rectangle();
extern int far setcolor();

/* Handle box corners. Uses setcolor and putpixel. */
void far BoxCorners(int x, int y, long corner, int light, int dark)
{
    setcolor(dark);
    rectangle(x, y, (*(int *)(char *)&corner) - 1, (*(int *)((char *)&corner
        + 2)) - 1);
    setcolor(light);
    rectangle(x + 1, y + 1, corner);
    putpixel(x, (*(int *)((char *)&corner + 2)), dark);
    putpixel((*(int *)(char *)&corner), y, dark);
}
