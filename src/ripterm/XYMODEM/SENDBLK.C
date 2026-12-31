/* Send a numbered block with its check value. */

extern char XyFmtSendingBlockLd[];  /* Format template for SendBlock */
extern char XyTxtSendingYmodemTermi[];  /* Display text for SendBlock */
extern char XyTxtSendingYmodemStart[];  /* Display text for SendBlock */
extern int far XferLog();
extern int far WriteTimed();
extern int far SendCheck();
extern int far SendBlockNo();
extern int far SendBlockType();

/* Send a numbered block with its check value. Uses XferLog and SendCheck. */
int far SendBlock(char far *transfer)
{
    if ((*(long far *)(transfer + 8))) {
        XferLog(transfer, XyFmtSendingBlockLd, ((*(long far *)(transfer + 8))
            + (-1L)));
    } else {
        if ((*(char far *)(*(char far * far *)(transfer + 32))) == 0) {
            XferLog(transfer, XyTxtSendingYmodemTermi);
        } else {
            XferLog(transfer, XyTxtSendingYmodemStart);
        }
    }
    if (!(SendBlockType(transfer))) {
        return 0;
    }
    if (!(SendBlockNo(transfer)) || (WriteTimed(transfer, (*(long far
        *)(transfer + 32)), (*(int far *)(transfer + 50)))) < 0 ||
        !(SendCheck(transfer))) {
        return 0;
    }
    return 1;
}
