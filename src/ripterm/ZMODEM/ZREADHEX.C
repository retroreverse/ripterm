/* Read a pair of hexadecimal digits. */

extern int ZGetChar(void *);

/* Read a pair of hexadecimal digits. Calls ZGetChar. */
int ZReadHex(void *xfer)
{
    int ch, value;  /* Result from ZGetChar */

    ch = ZGetChar(xfer);
    if (ch >= '0' && ch <= '9')
        value = ch - '0';
    else if (ch >= 'a' && ch <= 'f')
        value = ch - 'a' + 10;
    else
        return -1;
    value <<= 4;
    ch = ZGetChar(xfer);
    if (ch >= '0' && ch <= '9')
        return value + ch - '0';
    if (ch >= 'a' && ch <= 'f')
        return value + ch - 'a' + 10;
    return -1;
}
