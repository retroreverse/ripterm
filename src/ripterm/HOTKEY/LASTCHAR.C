/* Last RIP char. */

extern char far *RipBuffer;  /* RIP buffer shared across routines */
extern int RipLength;  /* RIP length shared across routines */

/* Check the final character in the RIP input buffer. */
int far LastRipChar(void)
{
    if (RipLength > 0) {
        return RipBuffer[RipLength - 1];
    }
    return 0;
}
