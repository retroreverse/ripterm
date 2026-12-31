/* Serial driver callback. */

/* Check port. */
int far PortCheck(long data, long value)
{
    if (!data) {
        if (value) ;
    }
    return 0;
}
