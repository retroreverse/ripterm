/* Char delay. */

extern long DefaultBaud;  /* Default baud shared across routines */

/* Delay character. Called by SendHost. */
long far CharDelay(void)
{
    return (char far *)((10000L / (DefaultBaud / 3L)) / 2L) + 1;
}
