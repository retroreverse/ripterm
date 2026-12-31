/* Check block no. */

extern char XyFmtDuplicateBlockLd[];
extern char XyFmtBadBlockNumberWait[];
extern int far XferLog();
extern int far SendNak();
extern int far SendAck();

int far CheckBlockNo(char far *transfer)
{
    if ((*(int far *)(transfer + 54)) == (((*(int far *)(transfer + 8)) - 1)
        & 255)) {
        if (!(SendAck(transfer))) {
            return 0;
        }
        (*(int far *)(transfer + 60))++;
        (*(int far *)(transfer + 62))++;
        XferLog(transfer, XyFmtDuplicateBlockLd, (*(long far *)(transfer +
            8)));
        return 0;
    }
    if ((*(int far *)(transfer + 54)) != ((*(int far *)(transfer + 8)) &
        255)) {
        if (!(SendNak(transfer))) {
            return 0;
        }
        (*(int far *)(transfer + 60))++;
        (*(int far *)(transfer + 62))++;
        XferLog(transfer, XyFmtBadBlockNumberWait, (*(long far *)(transfer +
            8)));
        return 0;
    }
    return 1;
}
