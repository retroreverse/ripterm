/* Check a received 32-bit frame trailer. */

extern char ZTxtReadcrc32BadCrc32[];  /* Display text for ZReadCrc32 */
extern char ZTxtReadcrc32GoodCrc32[];  /* Display text for ZReadCrc32 */
extern int far XferLog();
extern long far Crc32Block();
extern long far Crc32Char(char far *, char);

/* Local call target for BCC. The object joiner resolves ZReadChar in its own module. */
int far ZReadChar() { }

/* Check a received 32-bit frame trailer. Uses Crc32Block and XferLog. */
int far ZReadCrc32(char far *transfer, char length)
{
    int temp;
    int temp2;
    int temp3;
    int temp4;
    long offset;  /* Result from Crc32Block */

    offset = Crc32Block((*(int far *)(transfer + 50)), -1L, (*(long far
        *)(transfer + 32)));
    offset = Crc32Char((*(char far * *)&offset), length);
    temp = ZReadChar(transfer);
    if (temp >= 0) {
        temp2 = ZReadChar(transfer);
        if (temp2 >= 0) {
            temp3 = ZReadChar(transfer);
            if (temp3 >= 0) {
                temp4 = ZReadChar(transfer);
                offset = Crc32Char((*(char far * *)&offset), (*(char *)(char
                    *)&temp));
                offset = Crc32Char((*(char far * *)&offset), (*(char *)(char
                    *)&temp2));
                offset = Crc32Char((*(char far * *)&offset), (*(char *)(char
                    *)&temp3));
                offset = Crc32Char((*(char far * *)&offset), (*(char *)(char
                    *)&temp4));
                if (offset != (-558161693L)) {
                    XferLog(transfer, ZTxtReadcrc32BadCrc32);
                    return -1;
                }
                XferLog(transfer, ZTxtReadcrc32GoodCrc32);
                return 0;
            }
        }
    }
}
