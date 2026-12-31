/* Check a received 16-bit frame trailer. */

extern int far Crc16Block();
extern int far Crc16Char(int, char);

/* Local call target for BCC. The object joiner resolves ZReadChar in its own module. */
int far ZReadChar() { }

/* Check a received 16-bit frame trailer. Uses ZReadChar and Crc16Char. */
int far ZReadCrc16(char far *transfer, char length)
{
    int value, pos;  /* Result from ZReadChar, Result from Crc16Block */
    int temp;

    value = ZReadChar(transfer);
    if (value >= 0) {
        temp = ZReadChar(transfer);
        pos = Crc16Block((*(int far *)(transfer + 50)), 0, (*(long far
            *)(transfer + 32)));
        if (((((unsigned)(pos = Crc16Char(pos, length))) >> 8) & 255) !=
            value || (pos & 255) != temp) {
            return -1;
        }
        return 0;
    }
}
