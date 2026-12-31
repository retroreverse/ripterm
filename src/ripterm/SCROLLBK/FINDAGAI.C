/* Repeat the last search from the next history line. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;
extern unsigned HistoryPosSeg, WorkSeg;
extern int HistoryRows;
extern char ScrollbkTxtTextNotFound[];
extern char ScrollbkTxtNoMoreOccurences[];
extern char far *WorkBuf;
typedef struct Line {
    struct Line far *next;
} Line;
extern Line far *HistoryPos;
extern int far Message();

int far DrawHistory() { }
long far SearchHistory() { }
int far PositionHistory() { }

int far FindAgain(void)
{
    long found;
    Line far *saved;

    if (!WorkBuf[30000]) {
        Message(-1, ScrollbkTxtTextNotFound);
    } else {
        if (MK_FP(HistoryHeadSeg, HistoryHead)
            && HistoryRows < (long)MK_FP(HistoryCountHi, HistoryList)
            && HistoryPos->next) {
            saved = MK_FP(HistoryPosSeg, FP_OFF(HistoryPos));
            _AX = FP_SEG(HistoryPos->next);
            _DX = FP_OFF(HistoryPos->next);
            HistoryPosSeg = _AX;
            FP_OFF(HistoryPos) = _DX;
            if (!(found = SearchHistory((char far *)MK_FP(WorkSeg,
                FP_OFF(WorkBuf)) + 30000))) {
                _AX = FP_SEG(saved);
                _DX = FP_OFF(saved);
                HistoryPosSeg = _AX;
                FP_OFF(HistoryPos) = _DX;
                Message(363, ScrollbkTxtNoMoreOccurences);
            } else {
                PositionHistory(found);
                DrawHistory();
                return 1;
            }
        }
    }
    return 0;
}
