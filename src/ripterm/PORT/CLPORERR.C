/* Clear port error. */

/* Clear port error. */
void far ClearPortError(char far *port)
{
    (*(int far *)(port + 10)) = 0;
}
