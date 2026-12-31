/* Poll the receive queue until the deadline. */

extern long IdleHook;  /* Idle hook shared across routines */
extern long far Millis();

/* Poll the receive queue until the deadline. Calls Millis. */
int far GetTimed(char far *port, long value)
{
    long deadline;  /* Deadline */
    int ch;  /* Character code */

    deadline = ((Millis()) + value);
    while (!(((long (far *)())(*(long far *)(port + 70)))(port))) {
        if ((ch = ((int (far *)())IdleHook)(port)) < 0) {
            (*(int far *)(port + 10)) = ch;
            return;
        }
        if (value != (-1L) && (Millis()) >= deadline) {
            return -8;
        }
    }
    return ((int (far *)())(*(long far *)(port + 18)))(port);
}
