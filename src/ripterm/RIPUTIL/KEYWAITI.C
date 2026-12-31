/* Compare the BIOS keyboard head and tail. */

int far KeyWaiting(void)
{
    if ((*(int far *)((char far *)0L + 1050)) != (*(int far *)((char far *)0L
        + 1052))) {
        return 1;
    }
    return 0;
}
