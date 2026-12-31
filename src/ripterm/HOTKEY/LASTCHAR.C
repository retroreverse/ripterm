/* Last RIP char. */

extern char far *RipBuffer;
extern int RipLength;

int far LastRipChar(void)
{
    if (RipLength > 0) {
        return RipBuffer[RipLength - 1];
    }
    return 0;
}
