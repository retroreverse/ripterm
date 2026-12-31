/* Color text. */

extern int far outtextxy();
extern int far setcolor();

/* Handle color text. Calls setcolor and outtextxy. */
void far ColorText(int color, long point, long text)
{
    setcolor(color);
    outtextxy(point, text);
}
