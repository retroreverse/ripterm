/* Hold the break signal for the specified interval. */

typedef struct {
    int control[5], base;  /* Control, Base address */
    int head, tail, status[2], mask, flags, paused;  /* Queue cursors and flow control state */
    int state[3];  /* State */
    char input[4096];  /* Input buffer */
} Uart;

extern int far PortIn();
extern void far PortOut();
extern void far WaitTicks();

/* Hold the break signal for the specified interval. Uses PortIn and WaitTicks. */
int far SetLine(Uart far * far *port, int millis)
{
    int line, ticks;  /* Result from PortIn, Passed to WaitTicks */
    Uart far *uart = *port;  /* Serial controller state */

    ticks = millis * 18;
    ticks /= 1000;
    if (ticks <= 0)
        ticks = 1;
    line = PortIn(uart->base + 3);
    line |= 0x40;
    PortOut(uart->base + 3, line);
    WaitTicks(ticks);
    line &= ~0x40;
    PortOut(uart->base + 3, line);
    return 0;
}
