/* Printer timeout. */

extern char PrinterTxtPrinterNotRespondi[];
extern char PrinterTxtCancel[];
extern char PrinterTxtRetry[];
extern int far Question();

void far PrinterTimeout(void)
{
    Question(30, 60, PrinterTxtPrinterNotRespondi, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 359);
}
