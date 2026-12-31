/* Missing icon. */

extern int PenColor;  /* Pen color shared across routines */
extern int TextFace;  /* Text face shared across routines */
extern int CharSize;  /* Character size shared across routines */
extern char MissingIconData[];  /* Referenced by MissingIcon */
extern char IconTxtNotAvailable[];  /* Display text for MissingIcon */
extern int far outtextxy();
extern int far rectangle();
extern int far setcolor();
extern int far setlinestyle();
extern int far settextstyle();
extern int far textheight();
extern int far textwidth();
extern int far JustifyLeft();
extern long far Format();

/* Handle missing icon. Calls JustifyLeft and Format. */
void far MissingIcon(int value, int count, long target, long source)
{
    int length;  /* Result from textwidth */
    int length2;  /* Result from textwidth */
    int temp;
    int temp2;
    int temp3;
    int temp4;
    long offset;  /* Result from Format */
    long offset2;  /* Passed to textheight */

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
