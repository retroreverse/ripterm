/* Missing icon. */

extern int PenColor;
extern int TextFace;
extern int CharSize;
extern char MissingIconData[];
extern char IconTxtNotAvailable[];
extern int far outtextxy();
extern int far rectangle();
extern int far setcolor();
extern int far setlinestyle();
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();
extern int far JustifyLeft();
extern long far Format();

void far MissingIcon(int value, int count, long target, long source)
{
    int length;
    int length2;
    int temp;
    int temp2;
    int temp3;
    int temp4;
    long offset;
    long offset2;

    setcolor(12);
    setlinestyle(1, 0, 1);
    settextstyle(2, 0, 4);
    JustifyLeft();
    offset = Format(MissingIconData, target, source);
    length = textwidth(offset);
    length2 = textwidth((offset2 = IconTxtNotAvailable));
    temp3 = (length > length2 ? length : length2) + 25;
    temp = textheight(offset);
    temp2 = textheight(offset2);
    temp4 = (temp + temp2) + 20;
    rectangle(value, count, (value + temp3) - 1, (count + temp4) - 1);
    outtextxy(value + ((temp3 - length) / 2), count + 6, offset);
    outtextxy(value + ((temp3 - length2) / 2), (count + temp) + 11, offset2);
    setcolor(PenColor);
    setlinestyle(0, 0, 1);
    settextstyle(TextFace, 0, CharSize);
}
