/* Go to the first screen of scrollback. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;  /* Used together in FindAgain */
extern unsigned HistoryPos, HistoryPosSeg;  /* Used together in FindAgain */
extern int HistoryRows;  /* History rows shared across routines */

/* Go to the first screen of scrollback. */
int far HistoryTop(void)
{
    _AX = HistoryHeadSeg;
    _DX = HistoryHead;
    HistoryPosSeg = _AX;
    HistoryPos = _DX;
    if (!MK_FP(HistoryHeadSeg, HistoryHead) ||
        HistoryRows >= (long)MK_FP(HistoryCountHi, HistoryList))
        return 0;
    return 1;
}
