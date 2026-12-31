/* ZMODEM bin header. */

extern char ZTxtReadbinaryheaderda[];  /* Display text for ZBinHeader */
extern int far XferLog();
extern int far Crc16Char(int, char);
extern int far ZReadChar();

/* Handle the ZMODEM bin header step. Uses ZReadChar and XferLog. */
int far ZBinHeader(char far *transfer)
{
    int value, j, result2;  /* Result from Crc16Char, Result from ZReadChar */
    int result;  /* Result from ZReadChar */

    result = ZReadChar(transfer);
    if (result >= 0) {
        value = Crc16Char(0, (*(char *)(char *)&result));
        j = 0;
        do {
            result2 = ZReadChar(transfer);
            if (result2 < 0) {
                return result2;
            }
            (*(char far *)(transfer + j + 79)) = (char)result2;
            value = ((int (far *)(int, int))Crc16Char)(value, result2);
            j++;
        } while (j < 4);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        value = ((int (far *)(int, int))Crc16Char)(value, result2);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        value = ((int (far *)(int, int))Crc16Char)(value, result2);
        if (value) {
            XferLog(transfer, ZTxtReadbinaryheaderda);
            return -1;
        }
    }
    return result;
}
