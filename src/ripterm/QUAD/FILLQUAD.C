/* Four sided polygon. */

extern int far fillpoly();

/* Fill quad. Calls fillpoly. */
void far FillQuad(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int
    y4)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;
    int temp5;
    int temp6;
    int temp7;
    int temp8;
    int temp9;
    int temp10;

    temp10 = x1;
    temp9 = y1;
    temp8 = x2;
    temp7 = y2;
    temp6 = x3;
    temp5 = y3;
    temp4 = x4;
    temp3 = y4;
    temp2 = x1;
    temp = y1;
    fillpoly(5, (char far *)&temp10);
}
