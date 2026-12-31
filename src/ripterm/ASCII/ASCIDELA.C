/* Service the port between tenths of a second. */

extern void far delay(unsigned);

/* Local call target for BCC. The object joiner resolves AsciiPoll in its own module. */
int far AsciiPoll() {}

/* Service the port between tenths of a second. Calls AsciiPoll. */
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
