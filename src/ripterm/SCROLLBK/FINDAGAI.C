/* Repeat the last search from the next history line. */

#include <dos.h>

extern unsigned HistoryList, HistoryCountHi, HistoryHead, HistoryHeadSeg;  /* Used together in FindAgain */
extern unsigned HistoryPosSeg, WorkSeg;  /* Used together in FindAgain */
extern int HistoryRows;  /* History rows shared across routines */
extern char ScrollbkTxtTextNotFound[];  /* Display text for FindAgain */
extern char ScrollbkTxtNoMoreOccurences[];  /* Display text for FindAgain */
extern char far *WorkBuf;  /* Working buffer used by AboutPanel */
typedef struct Line {
    struct Line far *next;  /* Link to the next entry */
} Line;
extern Line far *HistoryPos;  /* History position shared across routines */
extern int far Message();

/* Local call target for BCC. The object joiner resolves DrawHistory in its own module. */
int far DrawHistory() { }
/* Local call target for BCC. The object joiner resolves SearchHistory in its own module. */
long far SearchHistory() { }
/* Local call target for BCC. The object joiner resolves PositionHistory in its own
   module. */
int far PositionHistory() { }

/* Repeat the last search from the next history line. Uses Message and DrawHistory. */
int far FindAgain(void)
{
    long found;  /* Result from SearchHistory */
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
