/* Window outline. */

extern int far line();
extern int far rectangle();
extern int far setcolor();

/* Draw rim. Uses setcolor and line. */
void far DrawRim(int x, int y, long corner, int light, int dark)
{
    setcolor(0);
    rectangle(x, y, corner);
    setcolor(light);
    line(x - 1, y - 1, (*(int *)(char *)&corner) + 1, y - 1);
    line(x - 1, y - 1, x - 1, (*(int *)((char *)&corner + 2)) + 1);
    setcolor(dark);
    line((*(int *)(char *)&corner) + 1, y - 1, (*(int *)(char *)&corner) + 1,
        (*(int *)((char *)&corner + 2)) + 1);
    line(x - 1, (*(int *)((char *)&corner + 2)) + 1, (*(int *)(char
        *)&corner) + 1, (*(int *)((char *)&corner + 2)) + 1);
}
