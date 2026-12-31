/* Go to the first screen of scrollback. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;
extern unsigned HistoryPos, HistoryPosSeg;
extern int HistoryRows;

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
