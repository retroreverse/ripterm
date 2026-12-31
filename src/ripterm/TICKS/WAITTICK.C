/* Wait ticks. */

extern long IdleHook;  /* Idle hook shared across routines */
extern long far Millis();

/* Wait ticks. Calls Millis. */
void far WaitTicks(int ticks)
{
    long deadline;  /* Deadline */

    deadline = ((Millis()) + (55L * ((long)(unsigned)ticks)));
    while ((Millis()) < deadline) {
        ((int (far *)())IdleHook)(0L);
    }
}
