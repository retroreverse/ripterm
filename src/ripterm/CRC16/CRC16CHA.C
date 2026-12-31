/* CRC 16 char. */

extern char CrcTable[];  /* Shared by Crc16Block and Crc16Char */

/* Update the 16-bit CRC with one byte. */
int far Crc16Char(unsigned crc, unsigned char ch)
{
    return (crc << 8) ^ (*(int *)&CrcTable[((crc >> 8) ^ ch) << 1]);
}
