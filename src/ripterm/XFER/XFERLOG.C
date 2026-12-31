/* Transfer log. */

extern int far vsprintf();

void far XferLog(char far *transfer, long fmt, int args)
{
    char far *argptr;
    char buf[82];

    if ((*(long far *)(transfer + 24))) {
        argptr = (char far *)&args;
        vsprintf(buf, fmt, argptr);
        ((int (far *)())(*(long far *)(transfer + 24)))(buf);
    }
}
