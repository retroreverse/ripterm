/* Print history. */

extern long HistoryList;
extern long HistoryHead;
extern int HistoryRows;
extern int PrintHistoryValue;
extern char ScrollbkTxtOneMomentPlease[];
extern char ScrollbkTxtPrintPageOrEntire[];
extern char ScrollbkTxtPage[];
extern char ScrollbkTxtBuffer[];
extern char ScrollbkFmtPrintingScrollbac[];
extern char ScrollbkTxtBuffer2[];
extern char ScrollbkTxtPage2[];
extern long HistoryPos;
extern int far bioskey();
extern int far PrintChar();
extern int far PrinterReady();
extern int far PrinterDone();
extern long far Format();
extern int far Question();
extern long far Notice();
extern int far CloseWindow();
extern int far CheckPrinter();

int far OutputHistory() { }

void far PrintHistory(void)
{
    int value;
    long window;

    if (CheckPrinter()) {
        value = Question(30, 60, ScrollbkTxtPrintPageOrEntire,
            ScrollbkTxtPage, ScrollbkTxtBuffer, 25, 48, 0, 362);
        if (value != (-1)) {
            PrintHistoryValue = value;
            if (PrinterReady()) {
                window = Notice(0, 7, 0, 1, 30, 60,
                    Format(ScrollbkFmtPrintingScrollbac, (PrintHistoryValue ?
                    ScrollbkTxtBuffer2 : ScrollbkTxtPage2), 1),
                    ScrollbkTxtOneMomentPlease);
                while (bioskey(1)) {
                    bioskey(0);
                }
                if (OutputHistory(PrintChar, (PrintHistoryValue ? HistoryHead
                    : HistoryPos), (PrintHistoryValue ? HistoryList :
                    (long)HistoryRows)) && window) {
                    CloseWindow(window);
                    window = 0L;
                }
                if (window) {
                    CloseWindow(window);
                }
                PrinterDone();
            }
        }
    }
}
