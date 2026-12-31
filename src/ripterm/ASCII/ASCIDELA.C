/* Service the port between tenths of a second. */

extern void far delay(unsigned);

int far AsciiPoll() {}

void far AsciiDelay(unsigned ticks)
{
    unsigned tick;
    int part;

    for (tick = 0; tick < ticks; tick++)
        for (part = 0; part < 10; part++) {
            while (AsciiPoll())
                ;
            delay(10);
        }
}
