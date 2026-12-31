/* Add a character to the RIP command line. */

extern char *RipBuffer;  /* RIP buffer shared across routines */
extern int RipLength;  /* RIP length shared across routines */

/* Add a character to the RIP command line. */
int AppendRip(unsigned char ch)
{
    if (RipLength == 4095)
        return 0;
    if (ch == 255)
        ch = ' ';
    RipBuffer[RipLength++] = ch;
    RipBuffer[RipLength] = 0;
    return 1;
}
