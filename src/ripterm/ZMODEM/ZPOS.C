/* Unpack the file position from a ZMODEM header. */

/* Unpack the file position from a ZMODEM header. Called by ZReadFileData. */
long ZPosition(unsigned char *state)
{
    return ((long)state[82] << 24) + ((long)state[81] << 16)
         + ((long)state[80] << 8) + (unsigned)state[79];
}
