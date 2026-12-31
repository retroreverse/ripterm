/* Database unpack size. */

/* Unpack database size. Called by DbBestFit. */
void far DbUnpackSize(char far *key, char far *size)
{
    (*(int far *)size) = (((*(signed char far *)(key + 1)) << 8) & (-256)) |
        ((*(signed char far *)(key + 2)) & 255);
}
