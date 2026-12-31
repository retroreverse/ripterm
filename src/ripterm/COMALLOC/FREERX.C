/* Free rx. */

extern int PortCount;  /* Port count shared across routines */
extern int far farfree();

/* Free receive. Calls farfree. */
void far FreeRx(int channel, long block)
{
    if (channel >= PortCount && channel < 35) {
        farfree(block);
    }
}
