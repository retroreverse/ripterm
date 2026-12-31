/* Char delay. */

extern long DefaultBaud;

long far CharDelay(void)
{
    return (char far *)((10000L / (DefaultBaud / 3L)) / 2L) + 1;
}
