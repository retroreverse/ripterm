/* Empty the RIP command buffer. */

extern char far *RipBuffer;  /* RIP buffer shared across routines */
extern int RipLength;  /* RIP length shared across routines */

/* Empty the RIP command buffer. Called by PlayRip and RipCommand. */
void far ClearRip(void)
{
    RipBuffer[RipLength = 0] = 0;
}
