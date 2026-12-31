/* ZMODEM send position. */

extern int far AbortXfer();
extern int far ZPutHex(char far *, char, char far *);

void far ZSendPosition(char far *transfer, char position)
{
    char low;
    char midLow;
    char midHigh;
    char high;

    if (!(AbortXfer(transfer))) {
        (*(unsigned char *)&low) = ((char)((int)((*(long far *)(transfer +
            12)) >> 24))) & 255;
        (*(unsigned char *)&midLow) = ((char)((int)((*(long far *)(transfer +
            12)) >> 16))) & 255;
        (*(unsigned char *)&midHigh) = ((char)((int)((*(long far *)(transfer
            + 12)) >> 8))) & 255;
        (*(unsigned char *)&high) = (*(char far *)(transfer + 12)) & 255;
        ZPutHex(transfer, position, (char far *)&high);
    }
}
