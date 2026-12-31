/* Alloc channel. */

extern int PortCount;  /* Port count shared across routines */
extern int far calloc();

/* Allocate channel. Calls calloc. */
long far AllocChannel(int channel, int block)
{
    if (channel >= PortCount && channel < 35) {
        calloc(1, block);
    } else {
        return 0L;
    }
}
