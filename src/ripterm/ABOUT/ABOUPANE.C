/* About panel. */

extern long MessageBuf;  /* Working buffer used by AboutPanel */
extern char AboutBlackPtr[];  /* Referenced by AboutPanel */
extern char AboutTxtRipscripTmGraphica[];  /* Display text for AboutPanel */
extern char AboutPanelData[];  /* Referenced by AboutPanel */
extern char AboutTxtTelegrafixCommunic[];  /* Display text for AboutPanel */
extern char AboutTxtAllRightsReserved[];  /* Display text for AboutPanel */
extern char AboutTxtRipscripGraphicsAl[];  /* Display text for AboutPanel */
extern char AboutTxtAnEntirelyNewAndIn[];  /* Display text for AboutPanel */
extern char AboutTxtMoreInformationOnR[];  /* Display text for AboutPanel */
extern char AboutTxt16458BolsaChica15[];  /* Display text for AboutPanel */
extern char AboutTxtHuntingtonBeachCa9[];  /* Display text for AboutPanel */
extern char AboutTxtVoice7143792131[];  /* Display text for AboutPanel */
extern char AboutTxtFax7143792132[];  /* Display text for AboutPanel */
extern char AboutTxtBbs7143792133[];  /* Display text for AboutPanel */
extern char AboutTxtRiptermAndRipscrip[];  /* Display text for AboutPanel */
extern char AboutFmtBackSS[];  /* Format template for AboutPanel */
extern char AboutFmtTextSS[];  /* Format template for AboutPanel */
extern long WorkBuf;  /* Working buffer used by AboutPanel */
extern int far bar();
extern int far outtextxy();
extern int far setcolor();
extern int far setfillstyle();
extern int far settextjustify();
extern int far settextstyle();
extern int far sprintf();

/* Local call target for BCC. The object joiner resolves AboutLines in its own module. */
int far AboutLines() { }
/* Local call target for BCC. The object joiner resolves AboutText in its own module. */
int far AboutText() { }

/* Paint product details and the optional background and text color labels. */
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
