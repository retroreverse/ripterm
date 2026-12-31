/* Make a position key with the high end first. */

extern char PositionTag;  /* Position tag shared across routines */

/* Make a position key with the high end first. */
void far DbPosKey(long pos, char far *key)
{
    *key++ = PositionTag;
    *key++ = (pos >> 24) & 255;
    *key++ = (pos >> 16) & 255;
    *key++ = (pos >> 8) & 255;
    *key = pos & 255;
}
