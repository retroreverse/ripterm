/* Free channel. */

extern int PortCount;  /* Port count shared across routines */
extern int far farfree();

/* Free channel. Calls farfree. */
void far FreeChannel(int channel, long block)
{
    if (channel >= PortCount && channel < 35 && block) {
        farfree(block);
    }
}
