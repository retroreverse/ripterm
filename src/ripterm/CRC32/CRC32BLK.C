/* CRC 32 block. */

extern char LongCrcTable[];

long far Crc32Block(int count, long crc, long buffer)
{
    char far *src;
    long shifted;
    long value;

    src = (*(char far * *)&buffer);
    while (count--) {
        shifted = (((unsigned long)crc >> 8) & 16777215L);
        value = (*(long *)&LongCrcTable[(((*(int *)(char *)&crc) ^
            (*(unsigned char far *)src)) & 255) << 2]);
        src++;
        crc = (shifted ^ value);
    }
    return crc;
}
