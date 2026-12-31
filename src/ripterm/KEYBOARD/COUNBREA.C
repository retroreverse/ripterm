/* Count break. */

/* Count break. */
void far CountBreak(char far *counter)
{
    (*(int far *)counter) = (*(int far *)counter) + 1;
}
