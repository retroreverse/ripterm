/* Alloc channel. */

extern int PortCount;
extern int far calloc();

long far AllocChannel(int channel, int block)
{
    if (channel >= PortCount && channel < 35) {
        calloc(1, block);
    } else {
        return 0L;
    }
}
