/* Print error. */

extern int far PrinterTimeout();
extern int far PrinterOffline();
extern int far PrinterPaper();
extern int far PrinterBusy();

/* Print error. Uses PrinterTimeout and PrinterBusy. */
int far PrintError(int status)
{
    if (status & 1) {
        if (!(PrinterTimeout())) {
            return 0;
        }
        return 2;
    }
    if (!(status & 16)) {
        if (!(PrinterOffline())) {
            return 0;
        }
        return 2;
    }
    if (status & 32) {
        if (!(PrinterPaper())) {
            return 0;
        }
        return 2;
    }
    if (!(status & 128) && !(PrinterBusy())) {
        return 0;
    }
    return 1;
}
