/* Patterned rectangle. */

extern int far bar();
extern int far rectangle();
extern int far setcolor();
extern int far setfillstyle();
extern int far setlinestyle();

/* Handle panel. Uses setlinestyle and bar. */
void far Panel(int x, int y, long corner, int border, int fill, int pattern)
{
    setlinestyle(0, 1, 1);
    setcolor(border);
    rectangle(x, y, corner);
    setfillstyle(pattern, fill);
    bar(x + 1, y + 1, (*(int *)(char *)&corner) - 1, (*(int *)((char
        *)&corner + 2)) - 1);
}
