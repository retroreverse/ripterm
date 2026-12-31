/* Title panel. */

extern long Version;  /* Version shared across routines */
extern char TitlepicFmtRiptermV77S[];  /* Format template for TitlePanel */
extern char TitlepicTxtWrittenByJeffReed[];  /* Display text for TitlePanel */
extern char TitlepicTxtCopyrightC199293T[];  /* Display text for TitlePanel */
extern char TitlepicTxtAllRightsReserved[];  /* Display text for TitlePanel */
extern int MaxY;  /* Maximum y shared across routines */
extern int MaxX;  /* Maximum x shared across routines */
extern int far bar();
extern int far outtextxy();
extern int far setcolor();
extern int far setfillstyle();
extern int far setlinestyle();
extern int far setpalette();
extern int far settextstyle();
extern int far sprintf();
extern int far JustifyLeft();
extern int far ColorText();
extern int far RaiseEdge();
extern int far DrawFrame();
extern int far RaisedCorners();
extern int far HideMouse();

/* Handle title panel. Uses HideMouse and ColorText. */
void far TitlePanel(void)
{
    int value, pos;  /* Passed to bar, Current position */
    int temp;
    int temp2;
    char buf[256];  /* Passed to sprintf */

    HideMouse();
    setcolor(0);
    setfillstyle(1, 7);
    setpalette(11, 41);
    value = 12;
    pos = 9;
    temp = MaxX - 12;
    temp2 = MaxY - 9;
    bar(value, pos, temp, temp2);
    RaiseEdge(value, pos, temp, temp2, 12, 9);
    RaisedCorners(value + 8, pos + 6, temp - 8, temp2 - 6);
    setlinestyle(0, 0, 1);
    JustifyLeft();
    DrawFrame(70, 90, 570, 145, 7, 6);
    setcolor(0);
    settextstyle(1, 0, 6);
    sprintf(buf, TitlepicFmtRiptermV77S, Version);
    ColorText(0, 86, 85, buf);
    outtextxy(87, 85, buf);
    outtextxy(88, 85, buf);
    outtextxy(89, 85, buf);
    outtextxy(87, 86, buf);
    outtextxy(88, 86, buf);
    outtextxy(89, 86, buf);
    outtextxy(90, 86, buf);
    ColorText(11, 85, 84, buf);
    outtextxy(86, 84, buf);
    outtextxy(87, 84, buf);
    outtextxy(88, 84, buf);
    DrawFrame(50, 192, 584, 258, 7, 6);
    settextstyle(2, 0, 6);
    ColorText(0, 136, 197, TitlepicTxtWrittenByJeffReed);
    outtextxy(137, 197, TitlepicTxtWrittenByJeffReed);
    ColorText(14, 135, 196, TitlepicTxtWrittenByJeffReed);
    outtextxy(136, 196, TitlepicTxtWrittenByJeffReed);
    ColorText(0, 64, 216, TitlepicTxtCopyrightC199293T);
    outtextxy(65, 216, TitlepicTxtCopyrightC199293T);
    ColorText(14, 63, 215, TitlepicTxtCopyrightC199293T);
    outtextxy(64, 215, TitlepicTxtCopyrightC199293T);
    ColorText(0, 233, 235, TitlepicTxtAllRightsReserved);
    outtextxy(234, 235, TitlepicTxtAllRightsReserved);
    ColorText(14, 232, 234, TitlepicTxtAllRightsReserved);
    outtextxy(233, 234, TitlepicTxtAllRightsReserved);
}
