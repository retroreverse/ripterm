/* Alloc tx. */

extern int PortCount;  /* Port count shared across routines */
extern int far calloc();

/* Allocate transmit. Calls calloc. */
long far AllocTx(int channel, int block)
{
    if (channel >= PortCount && channel < 35) {
        calloc(1, block);
    } else {
        return 0L;
    }
}
