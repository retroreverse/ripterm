/* Transfer labels. */

extern int XferMode;  /* Transfer mode shared across routines */
extern char TransferTxtFilename2[];  /* Display text for TransferLabels */
extern char TransferTxtFileSize[];  /* Display text for TransferLabels */
extern char TransferTxtBytesSent[];  /* Display text for TransferLabels */
extern char TransferTxtBytesRead[];  /* Display text for TransferLabels */
extern char TransferTxtRemaining[];  /* Display text for TransferLabels */
extern char TransferTxtElapsedTime[];  /* Display text for TransferLabels */
extern char TransferTxtTimeRemaining[];  /* Display text for TransferLabels */
extern char TransferTxtApproxCps[];  /* Display text for TransferLabels */
extern char TransferTxtErrorRetries[];  /* Display text for TransferLabels */
extern char TransferTxtBlockNumber[];  /* Display text for TransferLabels */
extern char far *XferWindow;  /* Transfer window shared across routines */
extern int far outtextxy();
extern int far setcolor();
extern int far ColorText();
extern int far InsetBox();

/* Handle transfer labels. Calls ColorText and InsetBox. */
void far TransferLabels(int value)
{
    char far *cursor;  /* Local copy of XferWindow */

    cursor = XferWindow;
    ColorText(0, (*(int far *)XferWindow) + 81, (*(int far *)(XferWindow +
        2)) + 38, TransferTxtFilename2);
    outtextxy((*(int far *)XferWindow) + 73, (*(int far *)(XferWindow + 2)) +
        51, TransferTxtFileSize);
    if (value) {
        outtextxy((*(int far *)XferWindow) + 65, (*(int far *)(XferWindow +
            2)) + 64, TransferTxtBytesSent);
    } else {
        outtextxy((*(int far *)XferWindow) + 65, (*(int far *)(XferWindow +
            2)) + 64, TransferTxtBytesRead);
    }
    outtextxy((*(int far *)XferWindow) + 73, (*(int far *)(XferWindow + 2)) +
        77, TransferTxtRemaining);
    outtextxy((*(int far *)XferWindow) + 49, (*(int far *)(XferWindow + 2)) +
        90, TransferTxtElapsedTime);
    outtextxy((*(int far *)XferWindow) + 33, (*(int far *)(XferWindow + 2)) +
        103, TransferTxtTimeRemaining);
    outtextxy((*(int far *)XferWindow) + 65, (*(int far *)(XferWindow + 2)) +
        116, TransferTxtApproxCps);
    outtextxy((*(int far *)XferWindow) + 41, (*(int far *)(XferWindow + 2)) +
        129, TransferTxtErrorRetries);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        36, ((*(int far *)cursor) + (*(int far *)(cursor + 4))) - 20, (*(int
        far *)(XferWindow + 2)) + 46);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        114, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 124);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        101, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 111);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        88, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 98);
    InsetBox((*(int far *)XferWindow) + 18, (*(int far *)(XferWindow + 2)) +
        158, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 168);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        49, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 59);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        62, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 72);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        75, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 85);
    InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow + 2)) +
        127, ((*(int far *)XferWindow) + (*(int far *)(XferWindow + 4))) - 20,
        (*(int far *)(XferWindow + 2)) + 137);
    if (!XferMode) {
        setcolor(0);
        outtextxy((*(int far *)XferWindow) + 49, (*(int far *)(XferWindow +
            2)) + 142, TransferTxtBlockNumber);
        InsetBox((*(int far *)XferWindow) + 153, (*(int far *)(XferWindow +
            2)) + 140, ((*(int far *)XferWindow) + (*(int far *)(XferWindow +
            4))) - 20, (*(int far *)(XferWindow + 2)) + 150);
    }
}
