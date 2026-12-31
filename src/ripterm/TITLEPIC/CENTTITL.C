/* Center the title over its shadow. */

extern int far outtextxy();
extern int far setcolor();
extern int far textwidth();
extern int far ColorText();

/* Center the title over its shadow. Calls ColorText. */
void far CenterTitle(int color, int left, int right, int y,
                     char far *title)
{
    int width;  /* Result from textwidth */

    if (!title)
        return;
    if (!*title)
        return;
    {
        width = textwidth(title);
        setcolor(0);
        if ((right - left) <= width) {
            outtextxy(left + 1, y + 1, title);
            ColorText(color, left, y, title);
        } else {
            outtextxy((left + (((right - left) - width) / 2)) + 1, y + 1,
                title);
            ColorText(color, left + (((right - left) - width) / 2), y, title);
        }
        setcolor(0);
    }
}
