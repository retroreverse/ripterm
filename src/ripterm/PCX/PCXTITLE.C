/* PCX title. */

extern long Version;  /* Version shared across routines */
extern char PcxTxtRiptermPcx[];  /* Display text for PcxTitle */
extern char PcxFmtRiptermVS[];  /* Format template for PcxTitle */
extern char PcxTxtCopyrightC199293Te[];  /* Display text for PcxTitle */
extern char PcxTxtAllRightsReserved[];  /* Display text for PcxTitle */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far line();
extern int far setcolor();
extern int far setfillstyle();
extern int far settextstyle();
extern int far sprintf();
extern int far JustifyLeft();
extern int far RaiseEdge();
extern int far CenterTitle();

/* Local call target for BCC. The object joiner resolves ReadPcx in its own module. */
int far ReadPcx() { }

/* Determine the pcx title. Uses ReadPcx and CenterTitle. */
int far PcxTitle(void)
{
    int value, pos;  /* Passed to bar, Current position */
    int temp;
    int temp2;
    char buf[80];  /* Passed to sprintf */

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
