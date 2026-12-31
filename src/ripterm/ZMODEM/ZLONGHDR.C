/* ZMODEM long header. */

extern char ZTxtReadbinaryheaderda2[];  /* Display text for ZLongHeader */
extern int far XferLog();
extern long far Crc32Char(char far *, char);
extern int far ZReadChar();

/* Handle the ZMODEM long header step. Uses ZReadChar and XferLog. */
int far ZLongHeader(char far *transfer)
{
    int i, result2;  /* Result from ZReadChar */
    int result;  /* Result from ZReadChar */
    long offset;  /* Result from Crc32Char */

    result = ZReadChar(transfer);
    if (result >= 0) {
        offset = Crc32Char((char far *)(-1L), (*(char *)(char *)&result));
        i = 0;
        do {
            result2 = ZReadChar(transfer);
            if (result2 < 0) {
                return result2;
            }
            (*(char far *)(transfer + i + 79)) = (char)result2;
            offset = ((long (far *)(char far *, int))Crc32Char)((*(char far *
                *)&offset), result2);
            i++;
        } while (i < 4);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        offset = ((long (far *)(char far *, int))Crc32Char)((*(char far *
            *)&offset), result2);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        offset = ((long (far *)(char far *, int))Crc32Char)((*(char far *
            *)&offset), result2);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        offset = ((long (far *)(char far *, int))Crc32Char)((*(char far *
            *)&offset), result2);
        result2 = ZReadChar(transfer);
        if (result2 < 0) {
            return result2;
        }
        offset = ((long (far *)(char far *, int))Crc32Char)((*(char far *
            *)&offset), result2);
        if (offset != (-558161693L)) {
            XferLog(transfer, ZTxtReadbinaryheaderda2);
            return -1;
        }
    }
    return result;
}
