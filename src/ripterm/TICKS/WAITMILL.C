/* Wait for the timer or an error from the idle routine. */

extern long far Millis(void);
extern int (far *IdleHook)(void *);

int far WaitMillis(void *port, long delay)
{
    long deadline;
    register int status;

    deadline = Millis() + delay;
    while (Millis() < deadline) {
        status = IdleHook(port);
        if (status < 0)
            return status;
    }
    return 0;
}
