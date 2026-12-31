/* Printer timeout. */

extern char PrinterTxtPrinterNotRespondi[];  /* Display text for PrinterTimeout */
extern char PrinterTxtCancel[];  /* Display text for PrinterBusy */
extern char PrinterTxtRetry[];  /* Display text for PrinterBusy */
extern int far Question();

/* Handle printer timeout. Calls Question. */
void far PrinterTimeout(void)
{
    Question(30, 60, PrinterTxtPrinterNotRespondi, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 359);
}
