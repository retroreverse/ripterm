/* Start clock. */

extern long StartTime;
extern long LastTime;

long far DosClock() { }

void far StartClock(void)
{
    StartTime = DosClock();
    LastTime = StartTime;
}
