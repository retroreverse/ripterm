/* Printer paper. */

extern char PrinterTxtCancel[];
extern char PrinterTxtRetry[];
extern char PrinterTxtPrinterOutPaperAdd[];
extern int far Question();

void far PrinterPaper(void)
{
    Question(30, 60, PrinterTxtPrinterOutPaperAdd, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 361);
}
