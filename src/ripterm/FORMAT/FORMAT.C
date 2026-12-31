/* Use the next of four buffers for nested calls. */

extern int FormatSlot;
extern char FormatBuf[];
extern int far vsprintf();

long far Format(long fmt, int args, int limit)
{
    char far *argptr;

    FormatSlot = (FormatSlot + 1) & 3;  /* allow nested calls */
    argptr = (char far *)&args;
    vsprintf(&FormatBuf[FormatSlot * 80], fmt, argptr);
    return &FormatBuf[FormatSlot * 80];
}
