/* About panel. */

extern long MessageBuf;
extern char AboutBlackPtr[];
extern char AboutTxtRipscripTmGraphica[];
extern char AboutPanelData[];
extern char AboutTxtTelegrafixCommunic[];
extern char AboutTxtAllRightsReserved[];
extern char AboutTxtRipscripGraphicsAl[];
extern char AboutTxtAnEntirelyNewAndIn[];
extern char AboutTxtMoreInformationOnR[];
extern char AboutTxt16458BolsaChica15[];
extern char AboutTxtHuntingtonBeachCa9[];
extern char AboutTxtVoice7143792131[];
extern char AboutTxtFax7143792132[];
extern char AboutTxtBbs7143792133[];
extern char AboutTxtRiptermAndRipscrip[];
extern char AboutFmtBackSS[];
extern char AboutFmtTextSS[];
extern long WorkBuf;
extern int far bar();
extern int far outtextxy();
extern int far setcolor();
extern int far setfillstyle();
extern int far settextjustify();
extern int far settextstyle();
extern int far sprintf();

int far AboutLines() { }
int far AboutText() { }

void far AboutPanel(char far *ptr, long value, int limit, long source, int
    flags)
{
    AboutLines((*(int far *)ptr) + 37, (*(int far *)(ptr + 2)) + 55, ((*(int
        far *)ptr) + (*(int far *)(ptr + 4))) - 35, (*(int far *)(ptr + 2)) +
        230, value);
    settextjustify(1, 2);
    settextstyle(2, 0, 4);
    AboutText(limit, source, 75, AboutTxtRipscripTmGraphica);
    AboutText(limit, source, 89, AboutPanelData);
    AboutText(limit, source, 99, AboutTxtAllRightsReserved);
    AboutText(limit, source, 113, MessageBuf);
    AboutText(limit, source, 127, AboutTxtRipscripGraphicsAl);
    AboutText(limit, source, 137, AboutTxtAnEntirelyNewAndIn);
    AboutText(limit, source, 151, AboutTxtMoreInformationOnR);
    AboutText(limit, source, 165, AboutTxtTelegrafixCommunic);
    AboutText(limit, source, 175, AboutTxt16458BolsaChica15);
    AboutText(limit, source, 185, AboutTxtHuntingtonBeachCa9);
    AboutText(limit, source, 199, AboutTxtVoice7143792131);
    AboutText(limit, (*(int *)(char *)&source), (*(int *)((char *)&source +
        2)) + 5, 209, AboutTxtFax7143792132);
    AboutText(limit, (*(int *)(char *)&source), (*(int *)((char *)&source +
        2)) + 5, 219, AboutTxtBbs7143792133);
    AboutText(limit, source, 233, AboutTxtRiptermAndRipscrip);
    settextjustify(0, 2);
    if (flags) {
        setcolor(0);
        setfillstyle(1, 7);
        bar((*(int far *)ptr) + 20, ((*(int far *)(ptr + 2)) + (*(int far
            *)(ptr + 6))) - 56, (*(int far *)ptr) + 400, ((*(int far *)(ptr +
            2)) + (*(int far *)(ptr + 6))) - 45);
        sprintf(WorkBuf, AboutFmtBackSS, (*(long *)&AboutBlackPtr[(*(int
            *)(char *)&value) << 2]), (*(long *)&AboutBlackPtr[(*(int
            *)((char *)&value + 2)) << 2]));
        outtextxy((*(int far *)ptr) + 20, ((*(int far *)(ptr + 2)) + (*(int
            far *)(ptr + 6))) - 56, WorkBuf);
        sprintf(WorkBuf, AboutFmtTextSS, (*(long *)&AboutBlackPtr[limit <<
            2]), (*(long *)&AboutBlackPtr[(*(int *)(char *)&source) << 2]));
        outtextxy((*(int far *)ptr) + 200, ((*(int far *)(ptr + 2)) + (*(int
            far *)(ptr + 6))) - 56, WorkBuf);
    }
}
