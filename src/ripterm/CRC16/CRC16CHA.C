/* CRC 16 char. */

extern char CrcTable[];

int far Crc16Char(unsigned crc, unsigned char ch)
{
    return (crc << 8) ^ (*(int *)&CrcTable[((crc >> 8) ^ ch) << 1]);
}
