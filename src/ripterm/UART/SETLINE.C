/* Hold the break signal for the specified interval. */

typedef struct {
    int control[5], base;
    int head, tail, status[2], mask, flags, paused;
    int state[3];
    char input[4096];
} Uart;

extern int far PortIn();
extern void far PortOut();
extern void far WaitTicks();

int far SetLine(Uart far * far *port, int millis)
{
    int line, ticks;
    Uart far *uart = *port;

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
