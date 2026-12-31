/* CRC 16 block. */

extern char CrcTable[];

int far Crc16Block(int count, int crc, long buffer)
{
    char far *src;

    src = (*(char far * *)&buffer);
    while (count--) {
        crc = (crc << 8) ^ (*(int *)&CrcTable[((((unsigned)crc) >> 8) ^
            (*(unsigned char far *)src)) << 1]);
        (*(int *)(char *)&src)++;
    }
    return crc;
}
