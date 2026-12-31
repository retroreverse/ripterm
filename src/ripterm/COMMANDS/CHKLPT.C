/* Check printer. */

extern int PrinterPort;  /* Printer port shared across routines */
extern char CommandsTxtPrinterPortNotSet[];  /* Display text for CheckPrinter */
extern char CommandsTxtNoPrinterSetupChe[];  /* Display text for CheckPrinter */
extern int far Message();

/* Check printer. Calls Message. */
int far CheckPrinter(void)
{
    if (!PrinterPort) {
        Message(-1, CommandsTxtPrinterPortNotSet);
    } else {
        if (PrinterPort == (-1)) {
            Message(-1, CommandsTxtNoPrinterSetupChe);
        } else {
            return 1;
        }
    }
    return 0;
}
