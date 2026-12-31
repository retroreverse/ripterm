/* Printer offline. */

extern char PrinterTxtCancel[];  /* Display text for PrinterBusy */
extern char PrinterTxtRetry[];  /* Display text for PrinterBusy */
extern char PrinterTxtPrinterOffLinePlea[];  /* Display text for PrinterOffline */
extern int far Question();

/* Handle printer offline. Calls Question. */
void far PrinterOffline(void)
{
    Question(30, 60, PrinterTxtPrinterOffLinePlea, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 360);
}
