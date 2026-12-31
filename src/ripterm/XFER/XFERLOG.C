/* Transfer log. */

extern int far vsprintf();

/* Log transfer. Calls vsprintf. */
void far XferLog(char far *transfer, long fmt, int args)
{
    char far *argptr;  /* Argptr */
    char buf[82];  /* Passed to vsprintf */

    if ((*(long far *)(transfer + 24))) {
        argptr = (char far *)&args;
        vsprintf(buf, fmt, argptr);
        ((int (far *)())(*(long far *)(transfer + 24)))(buf);
    }
}
