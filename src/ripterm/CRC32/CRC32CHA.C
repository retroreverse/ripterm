/* CRC 32 char. */

extern char LongCrcTable[];  /* Shared by Crc32Block and Crc32Char */

/* Update the 32-bit CRC with one byte. */
long far Crc32Char(long crc, unsigned char ch)
{
    long shifted;  /* Shifted */
    long value;

    shifted = (((unsigned long)crc >> 8) & 16777215L);
    value = (*(long *)&LongCrcTable[(((*(int *)(char *)&crc) ^ ch) & 255) <<
        2]);
    return (shifted ^ value);
}
