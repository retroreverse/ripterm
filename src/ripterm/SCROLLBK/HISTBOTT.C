/* Go to the last screen of scrollback. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;
extern unsigned HistoryPos, HistoryPosSeg;
extern int HistoryRows;
extern unsigned HistoryTail, HistoryTailSeg;
extern long far ListBack();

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
