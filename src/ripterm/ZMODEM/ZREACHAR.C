/* ZMODEM read char. */

extern char ZTxtReadbyteRemoteEndS[];  /* Display text for ZReadChar */
extern int far XferLog();
extern int far AbortXfer();
extern int far RxEmpty();
extern int far GetTimed();

/* Handle the ZMODEM read character step. Uses RxEmpty and XferLog. */
int far ZReadChar(char far *transfer)
{
    int result;  /* Result from GetTimed */

    (*(int far *)(transfer + 67)) = 0;
    if (RxEmpty((*(long far *)(transfer + 40))) && AbortXfer(transfer)) {
        return (*(int far *)(transfer + 48));
    }
    result = GetTimed((*(long far *)(transfer + 40)), 2500L);
    if (result >= 0 && result == 24) {
        (*(int far *)(transfer + 67))++;
        do {
            if (RxEmpty((*(long far *)(transfer + 40))) &&
                AbortXfer(transfer)) {
                return (*(int far *)(transfer + 48));
            }
            result = GetTimed((*(long far *)(transfer + 40)), 2500L);
            if (result < 0) {
                return result;
            }
            switch (result) {
            case 24:
                (*(int far *)(transfer + 67))++;
                continue;
            case 104:
            case 105:
            case 106:
            case 107:
                return result + 256;
            case 108:
                return 127;
            case 109:
                return 255;
            }
            return result ^ 64;
        } while ((*(int far *)(transfer + 67)) < 5);
        (*(int far *)(transfer + 48)) = -606;
        XferLog(transfer, ZTxtReadbyteRemoteEndS);
        return (*(int far *)(transfer + 48));
    }
    return result;
}
