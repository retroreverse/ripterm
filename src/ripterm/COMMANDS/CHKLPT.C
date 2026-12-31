/* Check printer. */

extern int PrinterPort;
extern char CommandsTxtPrinterPortNotSet[];
extern char CommandsTxtNoPrinterSetupChe[];
extern int far Message();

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
