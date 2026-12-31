/* Status divider. */

extern int MaxY;
extern int far line();
extern int far setcolor();

void far StatusDivider(int x)
{
    setcolor(15);
    line(x, MaxY - 12, x, MaxY);
    setcolor(8);
    line(x + 1, MaxY - 12, x + 1, MaxY);
    setcolor(0);
}
