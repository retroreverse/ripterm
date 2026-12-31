/* Go to the last screen of scrollback. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;  /* Used together in FindAgain */
extern unsigned HistoryPos, HistoryPosSeg;  /* Used together in FindAgain */
extern int HistoryRows;  /* History rows shared across routines */
extern unsigned HistoryTail, HistoryTailSeg;  /* Used together in AddHistoryText */
extern long far ListBack();

/* Go to the last screen of scrollback. Calls ListBack. */
int far HistoryBottom(void)
{
    _AX = HistoryHeadSeg;
    _DX = HistoryHead;
    HistoryPosSeg = _AX;
    HistoryPos = _DX;
    if (!MK_FP(HistoryHeadSeg, HistoryHead) ||
        HistoryRows >= (long)MK_FP(HistoryCountHi, HistoryList))
        return 0;
    ListBack(MK_FP(HistoryTailSeg, HistoryTail), (long)(HistoryRows - 1));
    HistoryPosSeg = _DX;
    HistoryPos = _AX;
    return 1;
}
