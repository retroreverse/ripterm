/* Wait ticks. */

extern long IdleHook;
extern long far Millis();

void far WaitTicks(int ticks)
{
    long deadline;

    deadline = ((Millis()) + (55L * ((long)(unsigned)ticks)));
    while ((Millis()) < deadline) {
        ((int (far *)())IdleHook)(0L);
    }
}
