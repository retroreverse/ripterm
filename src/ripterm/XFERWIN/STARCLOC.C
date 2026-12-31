/* Start clock. */

extern long StartTime;  /* Start time shared across routines */
extern long LastTime;  /* Last time shared across routines */

/* Local call target for BCC. The object joiner resolves DosClock in its own module. */
long far DosClock() { }

/* Start clock. Calls DosClock. */
void far StartClock(void)
{
    StartTime = DosClock();
    LastTime = StartTime;
}
