/* Shade box. */

extern int far line();
extern int far putpixel();
extern int far setcolor();

/* Handle shade box. Uses setcolor and putpixel. */
void far ShadeBox(int x, int y, long corner, int light, int dark, int face)
{
    setcolor(dark);
    line(x + 1, y, (*(int *)(char *)&corner) - 1, y);
    line(x, y + 1, x, (*(int *)((char *)&corner + 2)) - 1);
    setcolor(light);
    line(x + 1, (*(int *)((char *)&corner + 2)), (*(int *)(char *)&corner) -
        1, (*(int *)((char *)&corner + 2)));
    line((*(int *)(char *)&corner), y + 1, (*(int *)(char *)&corner), (*(int
        *)((char *)&corner + 2)) - 1);
    putpixel(x, y, face);
    putpixel(x, (*(int *)((char *)&corner + 2)), face);
    putpixel((*(int *)(char *)&corner), y, face);
    putpixel(corner, face);
}
