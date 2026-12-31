/* Compare the BIOS keyboard head and tail. */

/* Test whether a key is waiting to be read. */
int far KeyWaiting(void)
{
    if ((*(int far *)((char far *)0L + 1050)) != (*(int far *)((char far *)0L
        + 1052))) {
        return 1;
    }
    return 0;
}
