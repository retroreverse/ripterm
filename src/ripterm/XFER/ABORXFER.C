/* Abort transfer. */

extern char XferTxtTransferAborted[];  /* Display text for AbortXfer */
extern long XferKeyHook;  /* Shared by AbortXfer and SetXferKey */

/* Local call target for BCC. The object joiner resolves XferLog in its own module. */
int far XferLog() { }
/* Local call target for BCC. The object joiner resolves EndXfer in its own module. */
int far EndXfer() { }

/* Determine the abort transfer. Calls XferLog and EndXfer. */
int far AbortXfer(char far *transfer)
{
    int value;

    if ((*(long far *)(transfer + 28))) {
        ((int (far *)())(*(long far *)(transfer + 28)))(transfer);
    }
    if ((*(int far *)(transfer + 48)) == (-605)) {
        return 1;
    }
    if ((*(int far *)(transfer + 48)) < 0) return 0;
    value = ((int (far *)())XferKeyHook)(transfer);
    if (value) {
            (*(int far *)(transfer + 48)) = value;
            XferLog(transfer, XferTxtTransferAborted);
            EndXfer(transfer);
            return 1;
    }
    return 0;
}
