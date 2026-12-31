/* Plain label. */

extern int LabelInk;  /* Label ink shared across routines */
extern int HotlabelValue2;  /* Hotlabel value 2 shared across routines */
extern int HotlabelValue;  /* Hotlabel value shared across routines */
extern int far outtextxy();
extern int far setcolor();

/* Handle plain label. Calls setcolor and outtextxy. */
void far PlainLabel(long point, long text)
{
    HotlabelValue = (HotlabelValue2 = 0);
    setcolor(LabelInk);
    outtextxy(point, text);
}
