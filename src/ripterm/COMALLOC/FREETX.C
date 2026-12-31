/* Free tx. */

extern int PortCount;  /* Port count shared across routines */
extern int far farfree();

/* Free transmit. Calls farfree. */
void far FreeTx(int channel, long block)
{
    if (channel >= PortCount && channel < 35) {
        farfree(block);
    }
}
