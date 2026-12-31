/* Serial driver callback. */

int far PortCheck(long data, long value)
{
    if (!data) {
        if (value) ;
    }
    return 0;
}
