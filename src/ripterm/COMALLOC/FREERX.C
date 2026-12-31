/* Free rx. */

extern int PortCount;
extern int far farfree();

void far FreeRx(int channel, long block)
{
    if (channel >= PortCount && channel < 35) {
        farfree(block);
    }
}
