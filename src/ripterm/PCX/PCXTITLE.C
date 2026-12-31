/* PCX title. */

extern long Version;
extern char PcxTxtRiptermPcx[];
extern char PcxFmtRiptermVS[];
extern char PcxTxtCopyrightC199293Te[];
extern char PcxTxtAllRightsReserved[];
extern int MaxY;
extern int MaxX;
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far settextstyle();
extern int far sprintf();
extern int far JustifyLeft();
extern int far RaiseEdge();
extern int far CenterTitle();

int far ReadPcx() { }

int far PcxTitle(void)
{
    int value, pos;
    int temp;
    int temp2;
    char buf[80];

    if (!(ReadPcx(PcxTxtRiptermPcx))) {
        return 0;
    }
    value = 3;
    pos = 302;
    temp = MaxX - 3;
    temp2 = MaxY - 2;
    setfillstyle(1, 7);
    bar(value, pos, temp, temp2);
    RaiseEdge(value, pos, temp, temp2, 3, 2);
    setcolor(8);
    line(value + 1, pos, temp - 1, pos);
    line(value, pos + 1, value, temp2 - 1);
    setcolor(15);
    line(value + 1, temp2, temp - 1, temp2);
    line(temp, pos + 1, temp, temp2 - 1);
    sprintf(buf, PcxFmtRiptermVS, Version);
    JustifyLeft();
    settextstyle(1, 0, 2);
    CenterTitle(15, value, temp, pos - 3, buf);
    settextstyle(2, 0, 4);
    CenterTitle(14, value, temp, pos + 21, PcxTxtCopyrightC199293Te);
    CenterTitle(14, value, temp, pos + 32, PcxTxtAllRightsReserved);
    return 1;
}
