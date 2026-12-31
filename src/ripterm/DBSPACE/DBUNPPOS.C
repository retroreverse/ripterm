/* Read the file position following the key tag. */

/* Read the file position following the key tag. Called by DbGetBlock. */
void far DbUnpackPos(char far *key, long far *pos)
{
    *pos = ((long)key[1] << 24) | (((long)key[2] << 16) & 0xff0000L)
         | (((long)key[3] << 8) & 0xff00L) | ((long)key[4] & 255);
}
