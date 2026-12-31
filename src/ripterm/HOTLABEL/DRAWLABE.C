/* Draw label. */

extern int LabelInk;
extern int HotInk;
extern int HotlabelValue2;
extern int HotlabelValue;
extern int far moveto();
extern int far outtext();
extern int far setcolor();
extern long far strchr();
extern int far strcpy();

void far DrawLabel(long point, long text)
{
    char far *mark;
    char far *pos;
    char buf[256];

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
