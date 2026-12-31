/* Printer offline. */

extern char PrinterTxtCancel[];
extern char PrinterTxtRetry[];
extern char PrinterTxtPrinterOffLinePlea[];
extern int far Question();

void far PrinterOffline(void)
{
    Question(30, 60, PrinterTxtPrinterOffLinePlea, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 360);
}
