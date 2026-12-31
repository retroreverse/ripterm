/* Use the next of four buffers for nested calls. */

extern int FormatSlot;  /* Referenced by Format */
extern char FormatBuf[];  /* Working buffer used by Format */
extern int far vsprintf();

/* Use the next of four buffers for nested calls. Calls vsprintf. */
long far Format(long fmt, int args, int limit)
{
    char far *argptr;  /* Argptr */

    FormatSlot = (FormatSlot + 1) & 3;  /* allow nested calls */
    argptr = (char far *)&args;
    vsprintf(&FormatBuf[FormatSlot * 80], fmt, argptr);
    return &FormatBuf[FormatSlot * 80];
}
