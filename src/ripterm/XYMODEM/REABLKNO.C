/* Read block no. */

extern char XyFmtBadBlockNumbers02X[];  /* Format template for ReadBlockNo */
extern int far XferLog();
extern int far WaitInput();
extern int far GetTimed();
extern int far SendNak();

/* Read block no. Uses GetTimed and XferLog. */
int far ReadBlockNo(char far *transfer)
{
    int value, pos;  /* Result from GetTimed */

    value = GetTimed((*(long far *)(transfer + 40)), 1000L);
    pos = GetTimed((*(long far *)(transfer + 40)), 1000L);
    if (value < 0 || pos < 0 || ((~pos) & 255) != value) {
        if (!(SendNak(transfer))) {
            return 0;
        }
        if (!(WaitInput(transfer))) {
            return 0;
        }
        (*(int far *)(transfer + 60))++;
        (*(int far *)(transfer + 62))++;
        XferLog(transfer, XyFmtBadBlockNumbers02X, value, pos);
        return 0;
    }
    (*(int far *)(transfer + 54)) = value;
    return 1;
}
