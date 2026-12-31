/* Check a received 16-bit frame trailer. */

extern int far Crc16Block();
extern int far Crc16Char(int, char);

int far ZReadChar() { }

int far ZReadCrc16(char far *transfer, char length)
{
    int value, pos;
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
