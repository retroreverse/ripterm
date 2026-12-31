/* ZMODEM hex header. */

extern char ZTxtReadhexframeheader[];  /* Display text for ZHexHeader */
extern int far XferLog();
extern int far RxEmpty();
extern int far GetTimed();
extern int far Crc16Char(int, char);
extern int far WaitMillis();
extern int far ZReadHex();

/* Handle the ZMODEM hex header step. Uses ZReadHex and GetTimed. */
int far ZHexHeader(char far *transfer)
{
    int value, j, result2;  /* Result from Crc16Char, Result from ZReadHex */
    int result;  /* Result from ZReadHex */

    result = ZReadHex(transfer);
    if (result >= 0) {
        value = Crc16Char(0, (*(char *)(char *)&result));
        j = 0;
        do {
            result2 = ZReadHex(transfer);
            if (result2 < 0) {
                return result2;
            }
            (*(char far *)(transfer + j + 79)) = (char)result2;
            value = ((int (far *)(int, int))Crc16Char)(value, result2);
            j++;
        } while (j < 4);
        result2 = ZReadHex(transfer);
        if (result2 < 0) {
            return result2;
        }
        value = ((int (far *)(int, int))Crc16Char)(value, result2);
        result2 = ZReadHex(transfer);
        if (result2 < 0) {
            return result2;
        }
        value = ((int (far *)(int, int))Crc16Char)(value, result2);
        if (value) {
            XferLog(transfer, ZTxtReadhexframeheader);
        } else {
            WaitMillis((*(long far *)(transfer + 40)), 55L);
            j = 0;
        check:;
            if (RxEmpty((*(long far *)(transfer + 40)))) {
                goto resume;
            }
            result2 = GetTimed((*(long far *)(transfer + 40)), 1L);
            result2 &= 127;
            if (result2 == 10) {
                return result;
            }
            if (result2 == 13 || result2 == 17) {
                goto resume;
            }
        }
        return -1;
    resume:;
        j++;
        if (j < 5) {
            goto check;
        }
    }
    return result;
}
