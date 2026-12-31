/* Empty the RIP command buffer. */

extern char far *RipBuffer;
extern int RipLength;

void far ClearRip(void)
{
    RipBuffer[RipLength = 0] = 0;
}
