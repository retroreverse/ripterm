/* CRC 32 char. */

extern char LongCrcTable[];

long far Crc32Char(long crc, unsigned char ch)
{
    long shifted;
    long value;

    shifted = (((unsigned long)crc >> 8) & 16777215L);
    value = (*(long *)&LongCrcTable[(((*(int *)(char *)&crc) ^ ch) & 255) <<
        2]);
    return (shifted ^ value);
}
