/* Quote control characters on the way out. */

extern int PutTimed(void *, int);

/* Quote control characters on the way out. Calls PutTimed. */
int ZPutChar(void *xfer, char ch)
{
    int status;  /* Result from PutTimed */

    switch (ch & 255) {
    case 13: case 16: case 17: case 19: case 24:
    case 141: case 144: case 145: case 147:
        if ((status = PutTimed(xfer, 24)) < 0)
            return status;
        return PutTimed(xfer, ch ^ 64);
    default:
        return PutTimed(xfer, ch);
    }
}
