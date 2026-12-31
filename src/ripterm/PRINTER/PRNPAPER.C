/* Printer paper. */

extern char PrinterTxtCancel[];  /* Display text for PrinterBusy */
extern char PrinterTxtRetry[];  /* Display text for PrinterBusy */
extern char PrinterTxtPrinterOutPaperAdd[];  /* Display text for PrinterPaper */
extern int far Question();

/* Handle printer paper. Calls Question. */
void far PrinterPaper(void)
{
    Question(30, 60, PrinterTxtPrinterOutPaperAdd, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 361);
}
