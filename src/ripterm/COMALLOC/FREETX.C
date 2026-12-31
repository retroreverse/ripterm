/* Free tx. */

extern int PortCount;
extern int far farfree();

void far FreeTx(int channel, long block)
{
    if (channel >= PortCount && channel < 35) {
        farfree(block);
    }
}
