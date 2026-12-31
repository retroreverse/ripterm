/* Wait for the timer or an error from the idle routine. */

extern long far Millis(void);
extern int (far *IdleHook)(void *);  /* Idle hook shared across routines */

/* Wait for the timer or an error from the idle routine. Calls Millis and IdleHook. */
int far WaitMillis(void *port, long delay)
{
    long deadline;  /* Result from Millis */
    register int status;  /* Result from IdleHook */

    deadline = Millis() + delay;
    while (Millis() < deadline) {
        status = IdleHook(port);
        if (status < 0)
            return status;
    }
    return 0;
}
