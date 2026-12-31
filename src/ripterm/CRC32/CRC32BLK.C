/* CRC 32 block. */

extern char LongCrcTable[];  /* Shared by Crc32Block and Crc32Char */

/* Accumulate a 32-bit CRC over the supplied byte range. */
long far Crc32Block(int count, long crc, long buffer)
{
    char far *src;  /* Source address */
    long shifted;  /* Shifted */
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
