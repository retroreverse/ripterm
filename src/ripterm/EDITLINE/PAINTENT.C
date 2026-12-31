/* Paint entry. */

extern int EditWidth;  /* Edit width shared across routines */
extern int EditHeight;  /* Edit height shared across routines */
extern int far moveto();
extern int far outtext();
extern int far setcolor();
extern int far strlen();
extern int far FillPanel();

/* Paint entry. Calls FillPanel. */
void far PaintEntry(int x, int y, int ink, int paper, long text)
{
    if (paper != (-1)) {
        FillPanel(x, y + 4, (strlen(text)) * EditWidth, EditHeight + 7, paper,
            paper, 1);
    }
    moveto(x, y + 2);
    setcolor(ink);
    outtext(text);
}
