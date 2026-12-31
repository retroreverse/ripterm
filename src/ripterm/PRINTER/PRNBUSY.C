/* Printer busy. */

extern int PrinterPort;  /* Printer port shared across routines */
extern char PrinterTxtCancel[];  /* Display text for PrinterBusy */
extern char PrinterTxtRetry[];  /* Display text for PrinterBusy */
extern char PrinterTxtPrinterBusyWaitFew[];  /* Display text for PrinterBusy */
extern int far biosprint();
extern int far delay();
extern int far Question();

/* Determine the printer busy. Calls Question. */
int far PrinterBusy(void)
{
    int i;
    int temp;

    i = 0;
    do {
        delay(3);
        temp = biosprint(2, 0, PrinterPort - 1);
        if (temp & 128) {
            return 1;
        }
        i++;
    } while (i < 1500);
    return Question(30, 60, PrinterTxtPrinterBusyWaitFew, PrinterTxtCancel,
        PrinterTxtRetry, 46, 19, 0, 361);
}
