/* Draw label. */

extern int LabelInk;  /* Label ink shared across routines */
extern int HotInk;  /* Shared by DrawLabel and LabelColors */
extern int HotlabelValue2;  /* Hotlabel value 2 shared across routines */
extern int HotlabelValue;  /* Hotlabel value shared across routines */
extern int far moveto();
extern int far outtext();
extern int far setcolor();
extern long far strchr();
extern int far strcpy();

/* Draw label. Uses setcolor and outtext. */
void far DrawLabel(long point, long text)
{
    char far *mark;  /* Result from strchr */
    char far *pos;  /* Passed to strcpy */
    char buf[256];  /* Working buffer */

    HotlabelValue = (HotlabelValue2 = 0);
    setcolor(LabelInk);
    pos = buf;
    strcpy(pos, text);
    moveto(point);
    if ((mark = (char far *)strchr(pos, 126)) || (mark = (char far
        *)strchr(pos, 95))) {
        (*(char far *)mark) = 0;
        outtext(pos);
        pos = mark + 1;
        if (!(*(signed char far *)pos)) {
            return;
        }
        setcolor(HotInk);
        if (!(mark = (char far *)strchr(pos, 126)) && !(mark = (char far
            *)strchr(pos, 95))) {
            outtext(pos);
            setcolor(LabelInk);
            return;
        }
        (*(char far *)mark) = 0;
        outtext(pos);
        pos = mark + 1;
        setcolor(LabelInk);
        if (!(*(signed char far *)pos)) {
            return;
        }
    }
    outtext(pos);
}
