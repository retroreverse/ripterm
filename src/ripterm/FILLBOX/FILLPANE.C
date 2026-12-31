/* Filled panel. */

extern int far fillpoly();
extern int far setcolor();
extern int far setfillstyle();

/* Fill panel. Uses setcolor and fillpoly. */
void far FillPanel(int x, int y, int width, int height, int color, int size,
    int option)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;
    int temp5;
    int temp6;
    int temp7;
    int temp8;

    temp8 = x;
    temp7 = y;
    temp6 = (x + width) - 1;
    temp5 = y;
    temp4 = (x + width) - 1;
    temp3 = (y - height) + 1;
    temp2 = x;
    temp = (y - height) + 1;
    if (temp3 < 0) {
        temp3 = (temp = 0);
    }
    setcolor(size);
    setfillstyle(option, size);
    fillpoly(4, (char far *)&temp8);
    setcolor(color);
}
