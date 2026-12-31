/* Plain label. */

extern int LabelInk;
extern int HotlabelValue2;
extern int HotlabelValue;
extern int far outtextxy();
extern int far setcolor();

void far PlainLabel(long point, long text)
{
    HotlabelValue = (HotlabelValue2 = 0);
    setcolor(LabelInk);
    outtextxy(point, text);
}
