/* Free channel. */

extern int PortCount;
extern int far farfree();

void far FreeChannel(int channel, long block)
{
    if (channel >= PortCount && channel < 35 && block) {
        farfree(block);
    }
}
