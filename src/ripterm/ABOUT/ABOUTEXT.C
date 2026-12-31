/* About text. */

extern int far outtextxy();
extern int far setcolor();

/* Draw the offset shadow first, then paint the foreground lettering. */
void far AboutText(int value, int count, int limit, int mode, long offset)
{
    setcolor(count);
    outtextxy(limit + 1, mode + 1, offset);
    setcolor(value);
    outtextxy(limit, mode, offset);
}
