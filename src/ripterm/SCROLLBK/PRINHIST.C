/* Print history. */

extern long HistoryList;  /* History list shared across routines */
extern long HistoryHead;  /* History head shared across routines */
extern int HistoryRows;  /* History rows shared across routines */
extern int PrintHistoryValue;  /* Referenced by PrintHistory */
extern char ScrollbkTxtOneMomentPlease[];  /* Display text for PrintHistory */
extern char ScrollbkTxtPrintPageOrEntire[];  /* Display text for PrintHistory */
extern char ScrollbkTxtPage[];  /* Display text for PrintHistory */
extern char ScrollbkTxtBuffer[];  /* Display text for PrintHistory */
extern char ScrollbkFmtPrintingScrollbac[];  /* Format template for PrintHistory */
extern char ScrollbkTxtBuffer2[];  /* Display text for PrintHistory */
extern char ScrollbkTxtPage2[];  /* Display text for PrintHistory */
extern long HistoryPos;  /* History position shared across routines */
extern int far bioskey();
extern int far PrintChar();
extern int far PrinterReady();
extern int far PrinterDone();
extern long far Format();
extern int far Question();
extern long far Notice();
extern int far CloseWindow();
extern int far CheckPrinter();

/* Local call target for BCC. The object joiner resolves OutputHistory in its own module. */
int far OutputHistory() { }

/* Print history. Uses CheckPrinter and PrinterDone. */
void far PrintHistory(void)
{
    int value;  /* Result from Question */
    long window;  /* Result from Notice */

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
